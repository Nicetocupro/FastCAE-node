#pragma once

#include "viewmodel/node/BaseNodeDelegateModel.h"
#include <QtCore/QRandomGenerator>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>
#include <QtWidgets/QHBoxLayout>

class exampleNode6 : public BaseNodeDelegateModel
{
    NODE_MODEL_NAME("UndoRedoButtonsNode")
public:
    
    exampleNode6() : BaseNodeDelegateModel() {
        _nodeCaption = QStringLiteral("Initial Random Node");

        initializeDataVectors();

        // Create the embedded widget with Undo/Redo buttons
        _embeddedControlWidget = new QWidget();
        QHBoxLayout* layout = new QHBoxLayout(_embeddedControlWidget);
        layout->setContentsMargins(2,2,2,2); // Minimal margins
        layout->setSpacing(4);
        
        _undoButton = new QPushButton(tr("Undo"));
        _redoButton = new QPushButton(tr("Redo"));

        layout->addWidget(_undoButton);
        layout->addWidget(_redoButton);
        _embeddedControlWidget->setLayout(layout);

        // Initially disable buttons, their state will be updated by the signal
        _undoButton->setEnabled(false);
        _redoButton->setEnabled(false);

        // Connect button clicks to the node's undo/redo slots
        connect(_undoButton, &QPushButton::clicked, this, &BaseNodeDelegateModel::undo);
        connect(_redoButton, &QPushButton::clicked, this, &BaseNodeDelegateModel::redo);

        // Connect our model's undo/redo availability to update button states
        connect(this, &BaseNodeDelegateModel::undoRedoAvailabilityChanged,
                this, &exampleNode6::updateButtonStates);

        clearUndoStack(); // Start with a clean history for this node instance
    }
    
    QWidget* embeddedWidget() override {
        return _embeddedControlWidget;
    }

public Q_SLOTS:
    void onNodeDoubleClicked() override {
        int randomNumber = QRandomGenerator::global()->bounded(1, 101);
        setNodeCaption(QString("caption {%1}").arg(randomNumber));
    }

    // Slot to update button enabled states
    void updateButtonStates(bool canUndo, bool canRedo) {
        if (_undoButton) {
            _undoButton->setEnabled(canUndo);
        }
        if (_redoButton) {
            _redoButton->setEnabled(canRedo);
        }
    }

protected:
    void processInputs() override {
        // No data processing for this example node.
    }
private:
    QWidget* _embeddedControlWidget = nullptr;
    QPushButton* _undoButton = nullptr;
    QPushButton* _redoButton = nullptr;
};
REGISTER_NODE_MODEL(exampleNode6, "example");
