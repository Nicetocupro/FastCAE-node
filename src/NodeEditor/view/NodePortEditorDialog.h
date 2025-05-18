#pragma once

#include "DataTypeRegistry.hpp"
#include <QtNodes/Definitions>
#include <QDialog>
#include <memory> // For std::shared_ptr

#include "EditableFeature.h"

// Forward declarations
class QListWidget;
class QPushButton;
class QLineEdit;
class QComboBox;
class QGroupBox;
class QListWidgetItem;
class EditableNodeModel; // The specific model class we are editing


/**
 * @brief A dialog for interactively editing input and output ports of an EditableNodeModel.
 */
class NodePortEditorDialog : public QDialog
{
    Q_OBJECT // Required for slots

public:
    /**
     * @brief Constructor.
     * @param model The node model to be edited.
     * @param registry The data type registry for retrieving available types.
     * @param parent Optional parent widget.
     */
    NodePortEditorDialog(EditableFeature* feature,
                         QWidget* parent = nullptr);

    ~NodePortEditorDialog() override = default; // Default destructor

private Q_SLOTS:
    // Slots for button clicks
    void onAddInputClicked();
    void onAddOutputClicked();
    void onRemoveInputClicked();
    void onRemoveOutputClicked();
    void onMoveInputUpClicked();
    void onMoveInputDownClicked();
    void onMoveOutputUpClicked();
    void onMoveOutputDownClicked();

    // Slots for list selection changes
    void onInputSelectionChanged();
    void onOutputSelectionChanged();

    // Slot to update the model when edit fields change (optional, for live editing)
    void onEditFieldsChanged();

private:
    // Helper functions
    void setupUI();                   // Creates and arranges UI elements
    void populateLists();             // Fills the list widgets with the model's current ports
    void populateDataTypeComboBox();  // Fills the type combo box from the registry
    void populateEditFields();        // Fills the edit fields based on the current selection
    void clearEditFieldsAndSelection(QtNodes::PortType portTypeToKeepSelected = QtNodes::PortType::None); // Clears edit fields and optionally selection
    void updateButtonStates();        // Enables/disables buttons based on selection/status
    QtNodes::PortType getSelectedPortType() const; // Determines if input or output is selected
    QListWidgetItem* getSelectedItem() const;     // Gets the currently selected list item
    int getSelectedIndex() const;                   // Gets the index of the selected port

    // Pointers to the model and registry
    EditableFeature* _feature;

    // UI Elements
    QListWidget* _inputListWidget;
    QListWidget* _outputListWidget;

    QPushButton* _addInputButton;
    QPushButton* _removeInputButton;
    QPushButton* _moveInputUpButton;
    QPushButton* _moveInputDownButton;

    QPushButton* _addOutputButton;
    QPushButton* _removeOutputButton;
    QPushButton* _moveOutputUpButton;
    QPushButton* _moveOutputDownButton;

    QGroupBox* _editGroupBox;
    QLineEdit* _portNameLineEdit;
    QComboBox* _portTypeComboBox;
    QLineEdit* _portDefaultValueLineEdit; // Simple for now, treated as string

    QPushButton* _closeButton;

    // Prevents recursive updates while programmatically updating fields
    bool _isPopulatingFields = false;
};
