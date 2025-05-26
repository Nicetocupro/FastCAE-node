#pragma once

#include <QLabel>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDragLeaveEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QTimer>
#include <QDebug>
#include <QString>
#include <QByteArray>

#include "view/registry/DataTypeRegistry.h"
#include "view/type/MimeTypes.h"
#include "view/feature/NodeStateAccessorFeature.hpp"
#include "view/node/BaseNodeDelegateModel.h"
#include "view/type/CustomNodeData.h"

class DroppableLabel : public QLabel
{
    Q_OBJECT

public:
    DroppableLabel(PortType portType, PortIndex portIndex, BaseNodeDelegateModel* model, QWidget* parent = nullptr)
        : QLabel(parent), _portType(portType), _portIndex(portIndex), _model(model)
    {
        // Assert that the model is not null, vital for operation.
        Q_ASSERT(_model != nullptr && "DroppableLabel: Model cannot be null.");
        // Assert that this label is configured for an Input port, as it's a drop target.
        Q_ASSERT(_portType == PortType::In && "DroppableLabel: Must be configured for an Input port.");

        setAcceptDrops(true); // Enable drop events for this widget.
        setFrameShape(QFrame::StyledPanel); // Set a visual frame for the label.
        setAlignment(Qt::AlignCenter); // Align text to the center.
        setMinimumHeight(30); // Set a minimum height for the label.

        _originalStyleSheet = styleSheet(); // Save the original stylesheet to restore it later.
        _targetDataType = _model->dataType(PortType::In, _portIndex);
        // Get the expected data type for this drop target.

        updateDisplayText(); // Initialize or update the text displayed on the label.
        // Set a tooltip to inform the user what type of data can be dropped here.
        setToolTip(QString("Drop %1 data here for Input Port '%2'")
                   .arg(_targetDataType.name)
                   .arg(_model->portCaption(PortType::In, _portIndex)));
    }

    // Updates the text displayed on the label, usually showing current port info and value.
    void updateDisplayText()
    {
        if (!_model) return; // Guard against null model.

        NodeStateAccessorFeature accessor(_model); // Accessor to get model's internal data.
        const auto& inputDataVec = accessor.getInputData(); // Get the vector of input data.
        QString valueStr = "<No Data>"; // Default string if no data is present.

        // Check if the port index is valid and if data exists for this port.
        if (_portIndex < inputDataVec.size() && inputDataVec[_portIndex])
        {
            // Try to cast the NodeData to CustomNodeData to access extended methods.
            std::shared_ptr<CustomNodeData> customData = std::dynamic_pointer_cast<CustomNodeData>(
                inputDataVec[_portIndex]);
            if (customData)
            {
                valueStr = customData->toString(); // Get string representation from CustomNodeData.
            }
            else
            {
                // Fallback if it's not CustomNodeData but still valid NodeData.
                valueStr = QString("[%1]").arg(inputDataVec[_portIndex]->type().name);
            }
        }
        // Set the label text, combining port caption, type name, and current value.
        setText(QString("In '%1' (%2): %3")
                .arg(_model->portCaption(PortType::In, _portIndex))
                .arg(_targetDataType.name)
                .arg(valueStr));
    }

protected:
    // Called when a drag operation enters the widget's boundaries.
    void dragEnterEvent(QDragEnterEvent* event) override
    {
        qDebug() << "[DroppableLabel Port:" << _portIndex << "] dragEnterEvent";
        // Check if the drag operation contains data in our custom MIME type format for type ID.
        if (event->mimeData()->hasFormat(MIME_TYPE_KEY_TYPEID)) // Use constant from MimeTypes.h
        {
            // Accept the proposed action to allow dragMoveEvent and dropEvent,
            // even if types might not match yet. This ensures dragLeaveEvent is called.
            event->acceptProposedAction();

            QString draggedTypeId = QString::fromUtf8(event->mimeData()->data(MIME_TYPE_KEY_TYPEID));
            // Set stylesheet based on type compatibility for visual feedback.
            if (draggedTypeId == _targetDataType.id)
            {
                setStyleSheet("background-color: lightgreen; border: 2px solid green;"); // Compatible type.
            }
            else
            {
                setStyleSheet("background-color: lightcoral; border: 2px solid red;"); // Incompatible type.
            }
        }
        else
        {
            // If the MIME type is not what we expect, ignore the event.
            event->ignore();
        }
    }

    // Called when a drag operation is in progress over the widget.
    void dragMoveEvent(QDragMoveEvent* event) override
    {
        qDebug() << "[DroppableLabel Port:" << _portIndex << "] dragMoveEvent";
        // Similar logic to dragEnterEvent to provide continuous visual feedback.
        if (event->mimeData()->hasFormat(MIME_TYPE_KEY_TYPEID)) // Use constant from MimeTypes.h
        {
            event->acceptProposedAction(); // Continue accepting to ensure proper event flow.

            QString draggedTypeId = QString::fromUtf8(event->mimeData()->data(MIME_TYPE_KEY_TYPEID));
            // Update stylesheet based on type compatibility.
            if (draggedTypeId == _targetDataType.id)
            {
                setStyleSheet("background-color: lightgreen; border: 2px solid green;");
            }
            else
            {
                setStyleSheet("background-color: lightcoral; border: 2px solid red;");
            }
        }
        else
        {
            event->ignore(); // Ignore if the MIME type is not recognized.
        }
    }

    // Called when a drag operation leaves the widget's boundaries.
    void dragLeaveEvent(QDragLeaveEvent* event) override
    {
        qDebug() << "[DroppableLabel Port:" << _portIndex << "] dragLeaveEvent - Resetting style";
        setStyleSheet(_originalStyleSheet); // Restore the original stylesheet.
        event->accept(); // Accept the leave event itself.
    }

    // Called when the drop action is performed on the widget.
    // void dropEvent(QDropEvent* event) override
    // {
    //     qDebug() << "[DroppableLabel Port:" << _portIndex << "] dropEvent";
    //     setStyleSheet(_originalStyleSheet); // Reset stylesheet first, regardless of drop success.
    //
    //     // Check if the dropped data has the expected MIME type for type ID.
    //     if (event->mimeData()->hasFormat(MIME_TYPE_KEY_TYPEID)) // Use constant from MimeTypes.h
    //     {
    //         QString draggedTypeId = QString::fromUtf8(event->mimeData()->data(MIME_TYPE_KEY_TYPEID));
    //         // Perform the final, authoritative type check.
    //         if (draggedTypeId == _targetDataType.id)
    //         {
    //             // Create a new data instance of the dragged type.
    //             std::shared_ptr<QtNodes::NodeData> newDataInstance = DataTypeRegistry::instance().createDataInstance(draggedTypeId);
    //             if (newDataInstance && _model) // Ensure instance creation and model are valid.
    //             {
    //                 // Check for and process the actual value payload.
    //                 QByteArray valuePayload = event->mimeData()->data(MIME_TYPE_KEY_VALUE); // Use constant from MimeTypes.h
    //                 if (!valuePayload.isEmpty()) {
    //                     std::shared_ptr<CustomNodeData> customData = std::dynamic_pointer_cast<CustomNodeData>(newDataInstance);
    //                     if (customData) {
    //                         if(customData->fromString(QString::fromUtf8(valuePayload))) {
    //                             qDebug() << "  DroppableLabel: Data set for port" << _portIndex << "from value:" << QString::fromUtf8(valuePayload);
    //                         } else {
    //                             qDebug() << "  DroppableLabel: Failed to parse value:" << QString::fromUtf8(valuePayload) << "for port" << _portIndex;
    //                         }
    //                     } else {
    //                          qDebug() << "  DroppableLabel: New instance for port" << _portIndex << "is not CustomNodeData.";
    //                     }
    //                 } else {
    //                      qDebug() << "  DroppableLabel: No value payload for port" << _portIndex << "type:" << draggedTypeId;
    //                 }
    //
    //                 _model->setInData(newDataInstance, _portIndex); // Set the new data in the model.
    //                 updateDisplayText(); // Update the label to reflect the new data.
    //                 
    //                 // Provide brief visual feedback for a successful drop.
    //                 setStyleSheet("background-color: darkseagreen; border: 2px solid green;");
    //                 // Use a timer to revert to original style after a short delay.
    //                 QTimer::singleShot(500, this, [this](){ 
    //                     setStyleSheet(_originalStyleSheet); 
    //                     // updateDisplayText(); // Optionally update text again if needed after style reset.
    //                 });
    //
    //                 event->acceptProposedAction(); // Accept the drop action.
    //                 return; // Drop handled successfully.
    //             } else {
    //                 qDebug() << "  DroppableLabel: Failed to create data instance or model is null.";
    //             }
    //         } else {
    //             // Log if the type ID in the drop event does not match the target type ID.
    //             qDebug() << "  DroppableLabel: Drop type mismatch. Dragged:" << draggedTypeId << "Target:" << _targetDataType.id;
    //         }
    //     }
    //     // If any check fails or the MIME type is incorrect, ignore the drop action.
    //     event->ignore();
    // }

    // Called when the drop action is performed on the widget.
    // Inside DroppableLabel::dropEvent (simplified version)
    void dropEvent(QDropEvent* event) override
    {
        qDebug() << "[DroppableLabel Port:" << _portIndex << "] dropEvent. Target Type:" << _targetDataType.id;
        setStyleSheet(_originalStyleSheet); // Reset style first

        // Check if the MIME data contains the Type ID we expect for routing/initial check
        if (event->mimeData()->hasFormat(MIME_TYPE_KEY_TYPEID))
        {
            QString draggedTypeId = QString::fromUtf8(event->mimeData()->data(MIME_TYPE_KEY_TYPEID));

            // Perform the type compatibility check between the dragged data and the port
            if (draggedTypeId == _targetDataType.id)
            {
                // Use the new static method to parse the MIME data and get a populated CustomNodeData instance
                std::shared_ptr<CustomNodeData> parsedNodeData = CustomNodeData::createFromMimeData(event->mimeData());

                if (parsedNodeData && _model) // Check if parsing was successful and model is valid
                {
                    _model->setInData(parsedNodeData, _portIndex); // Set the new data in the model
                    updateDisplayText(); // Update the label to reflect the new data

                    // Provide brief visual feedback for a successful drop
                    setStyleSheet("background-color: darkseagreen; border: 2px solid green;");
                    QTimer::singleShot(500, this, [this]() { setStyleSheet(_originalStyleSheet); });

                    event->acceptProposedAction(); // Accept the drop action
                    qDebug() << "  Drop successful for type:" << draggedTypeId << "on port" << _portIndex;
                    return; // Drop handled successfully
                }
                else
                {
                    qWarning() << "  Drop failed for type:" << draggedTypeId << "on port" << _portIndex
                        << "- CustomNodeData::createFromMimeData returned null or model is invalid.";
                }
            }
            else
            {
                qDebug() << "  Drop type mismatch. Dragged:" << draggedTypeId << "Target:" << _targetDataType.id;
            }
        }
        else
        {
            qDebug() << "  Drop ignored: MIME data does not contain Type ID key:" << MIME_TYPE_KEY_TYPEID;
        }

        event->ignore(); // If any check fails, ignore the drop action
    }

private:
    PortType _portType;
    PortIndex _portIndex;
    BaseNodeDelegateModel* _model;
    QtNodes::NodeDataType _targetDataType;
    QString _originalStyleSheet;
};
