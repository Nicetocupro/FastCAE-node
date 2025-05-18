#include "NodePortEditorDialog.h"

#include "EditableNodeModel.h"    // Access to the model
#include "DataTypeRegistry.hpp"     // Access to the registry
#include "CustomNodeData.hpp"       // For potential type info (though not used directly here)
#include <QtNodes/Definitions> // For PortType

#include <QtWidgets> // Includes all necessary widget headers
#include <QDebug>

// Use QtNodes namespace explicitly to avoid ambiguity
using QtNodes::PortType;
using QtNodes::PortIndex;
using QtNodes::NodeDataType;
using QtNodes::InvalidPortIndex;

NodePortEditorDialog::NodePortEditorDialog(EditableFeature* feature,
                                           QWidget* parent)
    : QDialog(parent),
      _feature(feature),
      _inputListWidget(nullptr), // Initialize pointers to null
      _outputListWidget(nullptr),
      _addInputButton(nullptr),
      _removeInputButton(nullptr),
      _moveInputUpButton(nullptr),
      _moveInputDownButton(nullptr),
      _addOutputButton(nullptr),
      _removeOutputButton(nullptr),
      _moveOutputUpButton(nullptr),
      _moveOutputDownButton(nullptr),
      _editGroupBox(nullptr),
      _portNameLineEdit(nullptr),
      _portTypeComboBox(nullptr),
      _portDefaultValueLineEdit(nullptr),
      _closeButton(nullptr),
      _isPopulatingFields(false)
{
    if (!_feature)
    {
        qCritical() << "NodePortEditorDialog: Model pointer is null!";
        // Potentially throw an exception or disable the dialog
        return;
    }
    if (!_feature->getRegistry())
    {
        qCritical() << "NodePortEditorDialog: DataTypeRegistry pointer is null!";
        // Potentially throw an exception or disable the dialog
        return;
    }

    setWindowTitle(tr("Edit Node Ports: %1").arg(_feature->getModel()->caption()));
    setMinimumSize(600, 400);

    setupUI();
    populateDataTypeComboBox();
    populateLists();
    updateButtonStates();

    // Connect signals after setup
    connect(_inputListWidget, &QListWidget::currentItemChanged, this, &NodePortEditorDialog::onInputSelectionChanged);
    connect(_outputListWidget, &QListWidget::currentItemChanged, this, &NodePortEditorDialog::onOutputSelectionChanged);

    connect(_addInputButton, &QPushButton::clicked, this, &NodePortEditorDialog::onAddInputClicked);
    connect(_removeInputButton, &QPushButton::clicked, this, &NodePortEditorDialog::onRemoveInputClicked);
    connect(_moveInputUpButton, &QPushButton::clicked, this, &NodePortEditorDialog::onMoveInputUpClicked);
    connect(_moveInputDownButton, &QPushButton::clicked, this, &NodePortEditorDialog::onMoveInputDownClicked);

    connect(_addOutputButton, &QPushButton::clicked, this, &NodePortEditorDialog::onAddOutputClicked);
    connect(_removeOutputButton, &QPushButton::clicked, this, &NodePortEditorDialog::onRemoveOutputClicked);
    connect(_moveOutputUpButton, &QPushButton::clicked, this, &NodePortEditorDialog::onMoveOutputUpClicked);
    connect(_moveOutputDownButton, &QPushButton::clicked, this, &NodePortEditorDialog::onMoveOutputDownClicked);

    // Connect live editing (optional)
    // connect(_portNameLineEdit, &QLineEdit::textChanged, this, &NodePortEditorDialog::onEditFieldsChanged);
    // connect(_portTypeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
    //         &NodePortEditorDialog::onEditFieldsChanged);
    // connect(_portDefaultValueLineEdit, &QLineEdit::textChanged, this, &NodePortEditorDialog::onEditFieldsChanged);

    connect(_portNameLineEdit, &QLineEdit::editingFinished, this, &NodePortEditorDialog::onEditFieldsChanged);
    connect(_portDefaultValueLineEdit, &QLineEdit::editingFinished, this, &NodePortEditorDialog::onEditFieldsChanged);
    connect(_portTypeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &NodePortEditorDialog::onEditFieldsChanged);

    connect(_closeButton, &QPushButton::clicked, this, &QDialog::accept); // Closes the dialog
}

void NodePortEditorDialog::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Editing area
    _editGroupBox = new QGroupBox(tr("Selected Port Properties"));
    QFormLayout* editLayout = new QFormLayout(_editGroupBox);
    _portNameLineEdit = new QLineEdit();
    _portTypeComboBox = new QComboBox();
    _portDefaultValueLineEdit = new QLineEdit(); // Simple text field for default value
    editLayout->addRow(tr("Name:"), _portNameLineEdit);
    editLayout->addRow(tr("Data Type:"), _portTypeComboBox);
    editLayout->addRow(tr("Default Value:"), _portDefaultValueLineEdit);
    _editGroupBox->setEnabled(false); // Disabled by default until a port is selected

    // Areas for Input and Output lists
    QHBoxLayout* listsLayout = new QHBoxLayout();

    // Input side
    QVBoxLayout* inputAreaLayout = new QVBoxLayout();
    inputAreaLayout->addWidget(new QLabel(tr("Input Ports")));
    _inputListWidget = new QListWidget();
    _inputListWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    inputAreaLayout->addWidget(_inputListWidget);
    QHBoxLayout* inputButtonsLayout = new QHBoxLayout();
    _addInputButton = new QPushButton("+");
    _removeInputButton = new QPushButton("-");
    _moveInputUpButton = new QPushButton(tr("Up")); // Arrow icons would be better
    _moveInputDownButton = new QPushButton(tr("Down")); // Arrow icons would be better
    _addInputButton->setToolTip(tr("Add new input port (using properties below)"));
    _removeInputButton->setToolTip(tr("Remove selected input port"));
    _moveInputUpButton->setToolTip(tr("Move selected input port up"));
    _moveInputDownButton->setToolTip(tr("Move selected input port down"));
    inputButtonsLayout->addWidget(_addInputButton);
    inputButtonsLayout->addWidget(_removeInputButton);
    inputButtonsLayout->addStretch();
    inputButtonsLayout->addWidget(_moveInputUpButton);
    inputButtonsLayout->addWidget(_moveInputDownButton);
    inputAreaLayout->addLayout(inputButtonsLayout);

    // Output side
    QVBoxLayout* outputAreaLayout = new QVBoxLayout();
    outputAreaLayout->addWidget(new QLabel(tr("Output Ports")));
    _outputListWidget = new QListWidget();
    _outputListWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    outputAreaLayout->addWidget(_outputListWidget);
    QHBoxLayout* outputButtonsLayout = new QHBoxLayout();
    _addOutputButton = new QPushButton("+");
    _removeOutputButton = new QPushButton("-");
    _moveOutputUpButton = new QPushButton(tr("Up"));
    _moveOutputDownButton = new QPushButton(tr("Down"));
    _addOutputButton->setToolTip(tr("Add new output port (using properties below)"));
    _removeOutputButton->setToolTip(tr("Remove selected output port"));
    _moveOutputUpButton->setToolTip(tr("Move selected output port up"));
    _moveOutputDownButton->setToolTip(tr("Move selected output port down"));
    outputButtonsLayout->addWidget(_addOutputButton);
    outputButtonsLayout->addWidget(_removeOutputButton);
    outputButtonsLayout->addStretch();
    outputButtonsLayout->addWidget(_moveOutputUpButton);
    outputButtonsLayout->addWidget(_moveOutputDownButton);
    outputAreaLayout->addLayout(outputButtonsLayout);

    listsLayout->addLayout(inputAreaLayout);
    listsLayout->addLayout(outputAreaLayout);

    // Bottom buttons
    QHBoxLayout* bottomButtonLayout = new QHBoxLayout();
    _closeButton = new QPushButton(tr("Close"));
    bottomButtonLayout->addStretch();
    bottomButtonLayout->addWidget(_closeButton);

    // Add elements to the main layout
    mainLayout->addWidget(_editGroupBox);
    mainLayout->addLayout(listsLayout);
    mainLayout->addLayout(bottomButtonLayout);
}

void NodePortEditorDialog::populateDataTypeComboBox()
{
    _portTypeComboBox->clear();
    QList<NodeDataType> types = _feature->getRegistry()->getAvailableTypes();
    for (const NodeDataType& type : types)
    {
        // Store the ID in the user data role for later retrieval
        _portTypeComboBox->addItem(type.name, type.id);
    }
    _portTypeComboBox->model()->sort(0); // Sort by name
}

void NodePortEditorDialog::populateLists()
{
    // Block signals to prevent selection changes triggering while repopulating
    bool inputBlocked = _inputListWidget->blockSignals(true);
    bool outputBlocked = _outputListWidget->blockSignals(true);

    _inputListWidget->clear();
    _outputListWidget->clear();

    const auto& inputPorts = _feature->getPorts(PortType::In);
    for (PortIndex i = 0; i < inputPorts.size(); ++i)
    {
        const auto& portInfo = inputPorts[i];
        // Display name and type
        QListWidgetItem* item = new QListWidgetItem(QString("%1 (%2)").arg(portInfo.name).arg(portInfo.dataType.name));
        // Store the *original* model index in the item
        item->setData(Qt::UserRole, QVariant::fromValue(i));
        _inputListWidget->addItem(item);
    }

    const auto& outputPorts = _feature->getOutputPorts();
    for (PortIndex i = 0; i < outputPorts.size(); ++i)
    {
        const auto& portInfo = outputPorts[i];
        QListWidgetItem* item = new QListWidgetItem(QString("%1 (%2)").arg(portInfo.name).arg(portInfo.dataType.name));
        item->setData(Qt::UserRole, QVariant::fromValue(i));
        _outputListWidget->addItem(item);
    }

    _inputListWidget->blockSignals(inputBlocked);
    _outputListWidget->blockSignals(outputBlocked);

    // Clear edit fields as indices might be invalid
    clearEditFieldsAndSelection();
    updateButtonStates();
}

void NodePortEditorDialog::clearEditFieldsAndSelection(PortType portTypeToKeepSelected)
{
    _isPopulatingFields = true; // Prevent onEditFieldsChanged from firing

    _portNameLineEdit->clear();
    _portDefaultValueLineEdit->clear();
    _portTypeComboBox->setCurrentIndex(-1); // No selection
    _editGroupBox->setEnabled(false);

    // Deselect in lists unless one should remain selected
    if (portTypeToKeepSelected != PortType::In)
    {
        _inputListWidget->setCurrentItem(nullptr);
    }
    if (portTypeToKeepSelected != PortType::Out)
    {
        _outputListWidget->setCurrentItem(nullptr);
    }

    _isPopulatingFields = false;
}


void NodePortEditorDialog::populateEditFields()
{
    _isPopulatingFields = true; // Prevent slots firing

    QListWidgetItem* selectedItem = getSelectedItem();
    PortType selectedType = getSelectedPortType();

    if (selectedItem && selectedType != PortType::None)
    {
        PortIndex index = selectedItem->data(Qt::UserRole).toInt();
        const auto& ports = _feature->getPorts(selectedType);

        if (index >= 0 && static_cast<size_t>(index) < ports.size())
        {
            const PortInfo& portInfo = ports[index];

            _portNameLineEdit->setText(portInfo.name);
            _portDefaultValueLineEdit->setText(portInfo.defaultValue.toString()); // Simple string conversion

            // Find the correct type in the ComboBox
            int comboIndex = _portTypeComboBox->findData(portInfo.dataType.id);
            _portTypeComboBox->setCurrentIndex(comboIndex);

            _editGroupBox->setEnabled(true);
        }
        else
        {
            qWarning() << "populateEditFields: Index out of bounds or invalid.";
            clearEditFieldsAndSelection(); // Invalid state
        }
    }
    else
    {
        // No item selected, clear fields
        clearEditFieldsAndSelection();
    }

    _isPopulatingFields = false;
}

void NodePortEditorDialog::updateButtonStates()
{
    QListWidgetItem* selectedInputItem = _inputListWidget->currentItem();
    QListWidgetItem* selectedOutputItem = _outputListWidget->currentItem();
    int inputIndex = selectedInputItem ? _inputListWidget->row(selectedInputItem) : -1;
    int outputIndex = selectedOutputItem ? _outputListWidget->row(selectedOutputItem) : -1;
    int inputCount = _inputListWidget->count();
    int outputCount = _outputListWidget->count();

    // Input buttons
    _removeInputButton->setEnabled(selectedInputItem != nullptr);
    _moveInputUpButton->setEnabled(selectedInputItem != nullptr && inputIndex > 0);
    _moveInputDownButton->setEnabled(selectedInputItem != nullptr && inputIndex < inputCount - 1);

    // Output buttons
    _removeOutputButton->setEnabled(selectedOutputItem != nullptr);
    _moveOutputUpButton->setEnabled(selectedOutputItem != nullptr && outputIndex > 0);
    _moveOutputDownButton->setEnabled(selectedOutputItem != nullptr && outputIndex < outputCount - 1);

    // Enable editing group if a selection is made
    _editGroupBox->setEnabled(selectedInputItem != nullptr || selectedOutputItem != nullptr);
}

PortType NodePortEditorDialog::getSelectedPortType() const
{
    if (_inputListWidget->currentItem())
    {
        return PortType::In;
    }
    else if (_outputListWidget->currentItem())
    {
        return PortType::Out;
    }
    return PortType::None;
}

QListWidgetItem* NodePortEditorDialog::getSelectedItem() const
{
    if (_inputListWidget->currentItem())
    {
        return _inputListWidget->currentItem();
    }
    else if (_outputListWidget->currentItem())
    {
        return _outputListWidget->currentItem();
    }
    return nullptr;
}

int NodePortEditorDialog::getSelectedIndex() const
{
    QListWidgetItem* item = getSelectedItem();
    if (item)
    {
        // Retrieve the model index stored in the item's data
        return item->data(Qt::UserRole).toInt();
    }
    return InvalidPortIndex; // Or -1
}

// --- Slots ---

void NodePortEditorDialog::onInputSelectionChanged()
{
    if (_inputListWidget->currentItem())
    {
        // Deselect in the other list
        bool outputBlocked = _outputListWidget->blockSignals(true);
        _outputListWidget->setCurrentItem(nullptr);
        _outputListWidget->blockSignals(outputBlocked);
        populateEditFields();
    }
    else if (!_outputListWidget->currentItem())
    {
        // If neither list has selection
        populateEditFields(); // This will clear the fields
    }
    updateButtonStates();
}

void NodePortEditorDialog::onOutputSelectionChanged()
{
    if (_outputListWidget->currentItem())
    {
        // Deselect in the other list
        bool inputBlocked = _inputListWidget->blockSignals(true);
        _inputListWidget->setCurrentItem(nullptr);
        _inputListWidget->blockSignals(inputBlocked);
        populateEditFields();
    }
    else if (!_inputListWidget->currentItem())
    {
        // If neither list has selection
        populateEditFields(); // This will clear the fields
    }
    updateButtonStates();
}

void NodePortEditorDialog::onAddInputClicked()
{
    QString name = "New Input";

    int typeComboIndex = _portTypeComboBox->currentIndex();
    NodeDataType dataType = {"invalid", "Invalid"}; // Default
    if (typeComboIndex >= 0)
    {
        QString typeId = _portTypeComboBox->itemData(typeComboIndex).toString();
        dataType = _feature->getRegistry()->getType(typeId); // Get the full data type
    }
    else
    {
        dataType = _feature->getRegistry()->getAvailableTypes().first();
    }

    // Convert default value string to QVariant
    // TODO: Make this more type-safe based on selected dataType
    QVariant defaultValue = _portDefaultValueLineEdit->text();

    // Call the model to add the port
    PortIndex newIndex = _feature->getDynamicPortsNodeModel()->addPort(PortType::In, name, dataType, defaultValue);

    // Update UI
    populateLists();

    // Select the newly added item
    if (newIndex != InvalidPortIndex && newIndex < _inputListWidget->count())
    {
        _inputListWidget->setCurrentRow(newIndex);
    }
}

void NodePortEditorDialog::onAddOutputClicked()
{
    QString name = "New Output";

    int typeComboIndex = _portTypeComboBox->currentIndex();
    NodeDataType dataType = {"invalid", "Invalid"};
    if (typeComboIndex >= 0)
    {
        QString typeId = _portTypeComboBox->itemData(typeComboIndex).toString();
        dataType = _feature->getRegistry()->getType(typeId);
    }
    else
    {
        dataType = _feature->getRegistry()->getAvailableTypes().first();
    }

    // Outputs don't typically have default values set this way
    QVariant defaultValue;

    PortIndex newIndex = _feature->getDynamicPortsNodeModel()->addPort(PortType::Out, name, dataType, defaultValue);
    populateLists();
    if (newIndex != InvalidPortIndex && newIndex < _outputListWidget->count())
    {
        _outputListWidget->setCurrentRow(newIndex);
    }
}

void NodePortEditorDialog::onRemoveInputClicked()
{
    QListWidgetItem* selectedItem = _inputListWidget->currentItem();
    if (selectedItem)
    {
        PortIndex indexToRemove = getSelectedIndex(); // Use helper
        if (indexToRemove != InvalidPortIndex)
        {
            _feature->getDynamicPortsNodeModel()->removePort(PortType::In, indexToRemove);
            populateLists(); // Also clears selection and edit fields
        }
    }
}

void NodePortEditorDialog::onRemoveOutputClicked()
{
    QListWidgetItem* selectedItem = _outputListWidget->currentItem();
    if (selectedItem)
    {
        PortIndex indexToRemove = getSelectedIndex(); // Use helper
        if (indexToRemove != InvalidPortIndex)
        {
            _feature->getDynamicPortsNodeModel()->removePort(PortType::Out, indexToRemove);
            populateLists();
        }
    }
}

void NodePortEditorDialog::onMoveInputUpClicked()
{
    QListWidgetItem* selectedItem = _inputListWidget->currentItem();
    if (selectedItem)
    {
        PortIndex oldIndex = getSelectedIndex(); // Use helper
        if (oldIndex != InvalidPortIndex && oldIndex > 0)
        {
            PortIndex newIndex = oldIndex - 1;
            _feature->getDynamicPortsNodeModel()->movePort(PortType::In, oldIndex, newIndex);
            populateLists();
            // Re-select the moved item at its new index
            _inputListWidget->setCurrentRow(newIndex);
        }
    }
}

void NodePortEditorDialog::onMoveInputDownClicked()
{
    QListWidgetItem* selectedItem = _inputListWidget->currentItem();
    if (selectedItem)
    {
        PortIndex oldIndex = getSelectedIndex(); // Use helper
        if (oldIndex != InvalidPortIndex && oldIndex < _inputListWidget->count() - 1)
        {
            PortIndex newIndex = oldIndex + 1;
            _feature->getDynamicPortsNodeModel()->movePort(PortType::In, oldIndex, newIndex);
            populateLists();
            _inputListWidget->setCurrentRow(newIndex);
        }
    }
}

void NodePortEditorDialog::onMoveOutputUpClicked()
{
    QListWidgetItem* selectedItem = _outputListWidget->currentItem();
    if (selectedItem)
    {
        PortIndex oldIndex = getSelectedIndex(); // Use helper
        if (oldIndex != InvalidPortIndex && oldIndex > 0)
        {
            PortIndex newIndex = oldIndex - 1;
            _feature->getDynamicPortsNodeModel()->movePort(PortType::Out, oldIndex, newIndex);
            populateLists();
            _outputListWidget->setCurrentRow(newIndex);
        }
    }
}

void NodePortEditorDialog::onMoveOutputDownClicked()
{
    QListWidgetItem* selectedItem = _outputListWidget->currentItem();
    if (selectedItem)
    {
        PortIndex oldIndex = getSelectedIndex(); // Use helper
        if (oldIndex != InvalidPortIndex && oldIndex < _outputListWidget->count() - 1)
        {
            PortIndex newIndex = oldIndex + 1;
            _feature->getDynamicPortsNodeModel()->movePort(PortType::Out, oldIndex, newIndex);
            populateLists();
            _outputListWidget->setCurrentRow(newIndex);
        }
    }
}

void NodePortEditorDialog::onEditFieldsChanged()
{
    // If we are programmatically populating fields, do nothing
    if (_isPopulatingFields)
    {
        return;
    }

    PortType selectedType = getSelectedPortType();
    QListWidgetItem* selectedItem = getSelectedItem();

    if (selectedType != PortType::None && selectedItem)
    {
        PortIndex index = getSelectedIndex(); // Use helper
        if (index == InvalidPortIndex) return;

        QString newName = _portNameLineEdit->text().trimmed();
        NodeDataType newDataType = {"invalid", "Invalid"};
        QVariant newDefaultValue = _portDefaultValueLineEdit->text(); // Simple string conversion

        int comboIndex = _portTypeComboBox->currentIndex();
        if (comboIndex >= 0)
        {
            QString typeId = _portTypeComboBox->itemData(comboIndex).toString();
            newDataType = _feature->getRegistry()->getType(typeId);
        }
        else
        {
            qWarning() << "Edit Port: No data type selected.";
            // Maybe keep the old type? Or set to invalid?
            // For now, abort edit if no type selected
            return;
        }

        // Call the model's edit method
        bool changed = _feature->getDynamicPortsNodeModel()->editPort(selectedType, index, newName, newDataType,
                                                                    newDefaultValue);

        if (changed)
        {
            // Update the list item's text to reflect the change
            selectedItem->setText(QString("%1 (%2)").arg(newName).arg(newDataType.name));
        }
    }
}
