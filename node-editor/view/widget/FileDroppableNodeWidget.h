#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QDebug>

#include "viewmodel/node/BaseNodeDelegateModel.h"
#include "FileDroppableLabel.h"

class FileDroppableNodeWidget : public QWidget
{
    Q_OBJECT
public:
    FileDroppableNodeWidget(BaseNodeDelegateModel* model, QWidget* parent = nullptr)
        : QWidget(parent), _model(model)
    {
        Q_ASSERT(_model != nullptr && "FileDroppableNodeWidget: Model cannot be null.");
        
        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->setContentsMargins(5, 5, 5, 5);
        layout->setSpacing(5);

        unsigned int numInputPorts = _model->nPorts(PortType::In);
        qDebug() << "[FileDroppableNodeWidget] Creating" << numInputPorts << "FileDroppableLabel instances.";
        for (unsigned int i = 0; i < numInputPorts; ++i)
        {
            FileDroppableLabel* dropLabel = new FileDroppableLabel(
                PortType::In, // This label is for an Input port
                i,
                _model,
                this);

            layout->addWidget(dropLabel);
            qDebug() << "  [FileDroppableLabel Port:" << i << "] Created. Target Type:" << model->dataType(PortType::In, i).name;
        }
        setLayout(layout);

        // Adjust minimum size based on content if needed, or let it be handled by the node geometry.
        // Example:
        if (numInputPorts > 0) {
             setMinimumSize(200, numInputPorts * (35 + layout->spacing())); // Rough estimate
        } else {
            setMinimumSize(200, 40);
        }
    }

    // Optional: Method to refresh all droppable labels if their underlying data changes externally.
    void refreshAllDisplays() {
        for (FileDroppableLabel* label : findChildren<FileDroppableLabel*>()) {
            if (label) {
                label->updateDisplayText();
            }
        }
    }

private:
    BaseNodeDelegateModel* _model; // Non-owning pointer
};
