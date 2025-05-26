#pragma once

#include <QLabel>
#include <QDrag>
#include <QMimeData>      // Explicit include for QMimeData
#include <QMouseEvent>
#include <QPixmap>        // Explicit include for QPixmap
#include <QDebug>
#include <QString>        // Explicit include for QString
#include <QByteArray>     // Explicit include for QByteArray

#include "view/type/MimeTypes.h"
#include "view/feature/NodeStateAccessorFeature.hpp"
#include "view/type/CustomNodeData.h"
#include "view/node/BaseNodeDelegateModel.h"

class DraggableLabel : public QLabel
{
    Q_OBJECT
public:
    DraggableLabel(const QString& text, PortType portType, PortIndex portIndex, BaseNodeDelegateModel* model, QWidget* parent = nullptr)
        : QLabel(text, parent), _portType(portType), _portIndex(portIndex), _model(model)
    {
        setFrameShape(QFrame::StyledPanel);
        setAlignment(Qt::AlignCenter);
        setMinimumHeight(30);

        // if (_model) {
        //     QString currentValue = "N/A";
        //     if (_portType == PortType::In) { // We are dragging from input data
        //          NodeStateAccessorFeature accessor(_model); // Needs full definition of NodeStateAccessorFeature
        //          const auto& inputDataVec = accessor.getInputData();
        //          if (_portIndex < inputDataVec.size() && inputDataVec[_portIndex]) {
        //             std::shared_ptr<CustomNodeData> customData = std::dynamic_pointer_cast<CustomNodeData>(inputDataVec[_portIndex]); // Needs CustomNodeData
        //             if (customData) {
        //                 currentValue = customData->toString();
        //             } else {
        //                  currentValue = QString("[%1]").arg(inputDataVec[_portIndex]->type().name);
        //             }
        //          } else {
        //             currentValue = "Empty/Invalid Index";
        //          }
        //     }
        //     //
        //     // setToolTip(QString("Drag '%1' (%2) from Input Port '%3'") // Clarified for input port dragging
        //     //                .arg(currentValue)
        //     //                .arg(_model->dataType(_portType, _portIndex).name) // _portType should be In
        //     //                .arg(_model->portCaption(_portType, _portIndex)));
        // } else {
        //     setToolTip("Invalid model or port.");
        // }
    }

protected:
    void mousePressEvent(QMouseEvent* event) override
    {
        if (event->button() == Qt::LeftButton)
        {
            if (!_model) {
                qWarning() << "DraggableLabel: Model is null!";
                return;
            }

            if (_portType != PortType::In) { // Requirement is to drag from _inputData
                 qWarning() << "DraggableLabel: Misconfiguration - not set to drag from an Input port.";
                 return;
            }

            NodeStateAccessorFeature accessor(_model);
            QtNodes::NodeDataType dataType = _model->dataType(PortType::In, _portIndex);

            QMimeData* mimeData = nullptr;

            const auto& inputDataVec = accessor.getInputData();
            if (_portIndex < inputDataVec.size() && inputDataVec[_portIndex]) {
                std::shared_ptr<CustomNodeData> customData = std::dynamic_pointer_cast<CustomNodeData>(inputDataVec[_portIndex]);
                if (customData) {
                    mimeData = customData->toMimeData();
                    qDebug() << "DraggableLabel: Dragging type" << dataType.id << "value:" << customData->toString();
                } else {
                    qDebug() << "DraggableLabel: Input data at port" << _portIndex << "is not CustomNodeData. No value in MIME.";
                }
            } else {
                qWarning() << "DraggableLabel: No/invalid data at input port index:" << _portIndex;
                // Decide if you want to drag just type info or nothing
                // For now, we allow dragging type info even if data is null/invalid.
                // If you don't want this, return here.

                mimeData = new QMimeData();
                mimeData->setData(MIME_TYPE_KEY_TYPEID, dataType.id.toUtf8());
                mimeData->setData( MIME_TYPE_KEY_TYPENAME, dataType.name.toUtf8());
            }

            QDrag* drag = new QDrag(this);
            drag->setMimeData(mimeData);

            QPixmap pixmap(size());
            this->render(&pixmap); // Use 'this->' for clarity if render is also a member of a base.
            drag->setPixmap(pixmap);
            drag->setHotSpot(event->pos());

            drag->exec(Qt::CopyAction);
        } else {
            QLabel::mousePressEvent(event); // Call base class if not left button
        }
    }

private:
    PortType _portType; // Should be initialized to PortType::In for this logic
    PortIndex _portIndex;
    BaseNodeDelegateModel* _model; // Non-owning pointer
};
