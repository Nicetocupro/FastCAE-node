#pragma once

#include <qboxlayout.h>

#include "DraggableLabel.h"

class DraggableNodeWidget : public QWidget
{
    Q_OBJECT
public:
    DraggableNodeWidget(BaseNodeDelegateModel* model, QWidget* parent = nullptr)
        : QWidget(parent), _model(model)
    {
        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->setContentsMargins(5, 5, 5, 5);
        layout->setSpacing(5); // Adjusted spacing for vertical layout

        // Iterate over INPUT ports to create draggable labels for _inputData
        unsigned int numInputPorts = _model->nPorts(PortType::In);
        for (unsigned int i = 0; i < numInputPorts; ++i)
        {
            QtNodes::NodeDataType portDataType = _model->dataType(PortType::In, i);
            // The DraggableLabel now refers to an INPUT port
            DraggableLabel* dragLabel = new DraggableLabel(
                // Text can be adjusted to clarify it's from an input slot being dragged out
                QString("Drag %1 (from In Port %2)")
                    .arg(portDataType.name)
                    .arg(_model->portCaption(PortType::In, i)),
                PortType::In, // Specify that this label is for an Input port
                i,
                _model,
                this
            );
            dragLabel->setMinimumHeight(30); // Adjust size for vertical items
            dragLabel->setAlignment(Qt::AlignCenter);
            layout->addWidget(dragLabel);
        }
        setLayout(layout);
        // Adjust minimum size for vertical layout if needed
        // e.g., setMinimumSize(150, numInputPorts * 35 + (numInputPorts -1) * 5 + 10 );
        if (numInputPorts > 0) {
            setMinimumSize(150, numInputPorts * (30 + layout->spacing()) + layout->contentsMargins().top() + layout->contentsMargins().bottom() - layout->spacing());
        } else {
            setMinimumSize(150, 40);
        }
    }

private:
    BaseNodeDelegateModel* _model;
};

