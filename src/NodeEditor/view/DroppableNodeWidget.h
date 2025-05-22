#pragma once

#include <qboxlayout.h>

#include "DroppableLabel.h"

class DroppableNodeWidget : public QWidget
{
    Q_OBJECT
public:
    DroppableNodeWidget(BaseNodeDelegateModel* model, QWidget* parent = nullptr)
        : QWidget(parent), _model(model)
    {
        Q_ASSERT(_model != nullptr);
        // Using QVBoxLayout for vertical arrangement of drop targets, adjust if QHBoxLayout is preferred
        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->setContentsMargins(5, 5, 5, 5);
        layout->setSpacing(5);

        unsigned int numInputPorts = _model->nPorts(PortType::In);
        for (unsigned int i = 0; i < numInputPorts; ++i)
        {
            DroppableLabel* dropLabel = new DroppableLabel(
                PortType::In, // This label is for an Input port
                i,
                _model,
                this);
            dropLabel->setMinimumWidth(200); // Ensure labels are wide enough
            dropLabel->setMinimumHeight(40);
            layout->addWidget(dropLabel);
        }
        setLayout(layout);
        if (numInputPorts > 0) {
            setMinimumSize(160, numInputPorts * (30 + layout->spacing()) + layout->contentsMargins().top() + layout->contentsMargins().bottom() - layout->spacing());
        } else {
            setMinimumSize(160, 40);
        }
    }

    // Optional: Add a method to refresh all droppable labels if external changes occur
    void refreshAllDisplays() {
        for (DroppableLabel* label : findChildren<DroppableLabel*>()) {
            if (label) {
                label->updateDisplayText();
            }
        }
    }

private:
    BaseNodeDelegateModel* _model; // Non-owning pointer
};
