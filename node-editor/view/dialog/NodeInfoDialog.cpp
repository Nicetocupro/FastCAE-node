#include "NodeInfoDialog.h"

#include "InputValueDialog.h"
#include "viewmodel/registry/DataTypeRegistry.h"
#include "model/CustomNodeData.h"
#include "viewmodel/node/InspectableNodeModel.h"
#include <QtWidgets>

// Define column indices for clarity
namespace InputTableCols
{
    enum { Name, Type, Connections, Value, SetButton, Count };
}

namespace OutputTableCols
{
    enum { Name, Type, Connections, Value, Count };
}

NodeInfoDialog::NodeInfoDialog(BaseNodeDelegateModel* model,
                               QWidget* parent)
    : QDialog(parent), _stateAccessor(model)
{
    if (!_stateAccessor.getModel())
    {
        // Handle error: model pointer is null
        QMessageBox::critical(this, tr("Error"), tr("Node model is null."));
        return;
    }

    setWindowTitle(tr("Node Information: %1").arg(_stateAccessor.getCaption())); // 设置窗口标题“节点信息：...”
    setMinimumSize(600, 400); // Set a reasonable minimum size

    // --- Caption Edit ---
    QLabel* captionLabel = new QLabel(tr("Caption:"));
    _captionEdit = new QLineEdit(_stateAccessor.getCaption());
    connect(_captionEdit, &QLineEdit::textEdited, this, &NodeInfoDialog::onCaptionEdited);

    setupTables(); // Create and configure tables
    populateTables(); // Fill tables with data from the model

    _closeButton = new QPushButton(tr("Close")); // “关闭”
    connect(_closeButton, &QPushButton::clicked, this, &QDialog::accept); // Close on button click

    // --- Layout ---
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Caption Row
    QHBoxLayout* captionLayout = new QHBoxLayout();
    captionLayout->addWidget(captionLabel);
    captionLayout->addWidget(_captionEdit);
    mainLayout->addLayout(captionLayout);

    QSplitter* splitter = new QSplitter(Qt::Vertical); // Allow resizing sections

    QWidget* inputGroup = new QWidget();
    QVBoxLayout* inputLayout = new QVBoxLayout(inputGroup);
    inputLayout->addWidget(new QLabel(tr("<b>Inputs:</b>"))); // “输入：”
    inputLayout->addWidget(_inputTable);
    splitter->addWidget(inputGroup);

    QWidget* outputGroup = new QWidget();
    QVBoxLayout* outputLayout = new QVBoxLayout(outputGroup);
    outputLayout->addWidget(new QLabel(tr("<b>Outputs:</b>"))); // “输出：”
    outputLayout->addWidget(_outputTable);
    splitter->addWidget(outputGroup);

    mainLayout->addWidget(splitter);

    QHBoxLayout* bottomLayout = new QHBoxLayout();
    bottomLayout->addStretch();
    bottomLayout->addWidget(_closeButton);
    mainLayout->addLayout(bottomLayout);

    splitter->setStretchFactor(0, 1); // Give more space to inputs initially
    splitter->setStretchFactor(1, 1);
}

void NodeInfoDialog::setupTables()
{
    // --- Input Table Setup ---
    _inputTable = new QTableWidget();
    _inputTable->setColumnCount(InputTableCols::Count);
    // --- CHANGED Header ---
    _inputTable->setHorizontalHeaderLabels({tr("Name"), tr("Type"), tr("Connections"), tr("Current Value"), ""});
    // Updated header
    _inputTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    _inputTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    _inputTable->verticalHeader()->setVisible(false);
    _inputTable->horizontalHeader()->setStretchLastSection(false);
    _inputTable->horizontalHeader()->setSectionResizeMode(InputTableCols::Name, QHeaderView::ResizeToContents);
    _inputTable->horizontalHeader()->setSectionResizeMode(InputTableCols::Type, QHeaderView::ResizeToContents);
    // --- CHANGED Column ---
    _inputTable->horizontalHeader()->setSectionResizeMode(InputTableCols::Connections, QHeaderView::ResizeToContents);
    // Resize connection count
    _inputTable->horizontalHeader()->setSectionResizeMode(InputTableCols::Value, QHeaderView::Stretch);
    _inputTable->horizontalHeader()->setSectionResizeMode(InputTableCols::SetButton, QHeaderView::ResizeToContents);

    // --- Output Table Setup ---
    _outputTable = new QTableWidget();
    _outputTable->setColumnCount(OutputTableCols::Count);
    // --- CHANGED Header ---
    _outputTable->setHorizontalHeaderLabels({tr("Name"), tr("Type"), tr("Connections"), tr("Current Value")});
    // Updated header
    _outputTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    _outputTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    _outputTable->verticalHeader()->setVisible(false);
    _outputTable->horizontalHeader()->setStretchLastSection(true);
    _outputTable->horizontalHeader()->setSectionResizeMode(OutputTableCols::Name, QHeaderView::ResizeToContents);
    _outputTable->horizontalHeader()->setSectionResizeMode(OutputTableCols::Type, QHeaderView::ResizeToContents);
    // --- CHANGED Column ---
    _outputTable->horizontalHeader()->setSectionResizeMode(OutputTableCols::Connections, QHeaderView::ResizeToContents);
    // Resize connection count
    _outputTable->horizontalHeader()->setSectionResizeMode(OutputTableCols::Value, QHeaderView::Stretch);
}

void NodeInfoDialog::populateTables()
{
    if (!_stateAccessor.getModel()) return;

    // --- Populate Input Table ---
    unsigned int inputCount = _stateAccessor.getModel()->nPorts(PortType::In);
    _inputTable->setRowCount(inputCount);
    for (int i = 0; i < inputCount; ++i)
    {
        if (i >= _stateAccessor.getInputPorts().size()) continue; // Bounds check
        const PortInfo& portInfo = _stateAccessor.getInputPorts().at(i);

        // Name & Type
        _inputTable->setItem(i, InputTableCols::Name, new QTableWidgetItem(portInfo.name));
        _inputTable->setItem(i, InputTableCols::Type, new QTableWidgetItem(portInfo.dataType.name));

        // --- CHANGED: Connections Column ---
        QTableWidgetItem* connectionItem = new QTableWidgetItem(QString::number(portInfo.connectionCount));
        // Show the count
        connectionItem->setTextAlignment(Qt::AlignCenter);
        _inputTable->setItem(i, InputTableCols::Connections, connectionItem); // Use new column index

        // Current Value
        displayValueInCell(_inputTable, i, InputTableCols::Value, _stateAccessor.getInputData().at(i));
        // Access protected member

        // --- CHANGED: Set Value Button Logic ---
        // Enable button only if connection count is 0 and registry exists
        if (portInfo.connectionCount == 0)
        {
            QPushButton* setButton = new QPushButton(tr("Set...")); // “设置...”
            setButton->setProperty("portIndex", QVariant::fromValue(i));
            connect(setButton, &QPushButton::clicked, this, &NodeInfoDialog::onSetInputValueClicked);
            _inputTable->setCellWidget(i, InputTableCols::SetButton, setButton);
        }
        else
        {
            // Show reason why button is disabled
            QString reason = (portInfo.connectionCount > 0)
                                 ? tr("Connected (%1)").arg(portInfo.connectionCount)
                                 : tr("No Registry"); // “已连接 (number)” / “无注册表”
            _inputTable->setItem(i, InputTableCols::SetButton, new QTableWidgetItem(reason));
            _inputTable->item(i, InputTableCols::SetButton)->setTextAlignment(Qt::AlignCenter);
            _inputTable->item(i, InputTableCols::SetButton)->setFlags(
                _inputTable->item(i, InputTableCols::SetButton)->flags() & ~Qt::ItemIsEnabled);
        }
    }
    _inputTable->resizeRowsToContents();


    // --- Populate Output Table ---
    unsigned int outputCount = _stateAccessor.getModel()->nPorts(PortType::Out);
    _outputTable->setRowCount(outputCount);
    for (int i = 0; i < outputCount; ++i)
    {
        if (i >= _stateAccessor.getOutputPorts().size()) continue; // Bounds check
        const PortInfo& portInfo = _stateAccessor.getOutputPorts().at(i);

        // Name & Type
        _outputTable->setItem(i, OutputTableCols::Name, new QTableWidgetItem(portInfo.name));
        _outputTable->setItem(i, OutputTableCols::Type, new QTableWidgetItem(portInfo.dataType.name));

        // --- CHANGED: Connections Column ---
        QTableWidgetItem* connectionItem = new QTableWidgetItem(QString::number(portInfo.connectionCount));
        // Show the count
        connectionItem->setTextAlignment(Qt::AlignCenter);
        _outputTable->setItem(i, OutputTableCols::Connections, connectionItem); // Use new column index

        // Current Value
        displayValueInCell(_outputTable, i, OutputTableCols::Value, _stateAccessor.getOutputData().at(i));
    }
    _outputTable->resizeRowsToContents();
}

// Helper to display data, handling long strings and nullptrs
void NodeInfoDialog::displayValueInCell(QTableWidget* table, int row, int col,
                                        const std::shared_ptr<QtNodes::NodeData>& data)
{
    QString valueStr = tr("<N/A>"); // Default if no data
    QString fullValueStr; // For tooltip

    if (data)
    {
        // Try casting to CustomNodeData to get string representation
        auto customData = std::dynamic_pointer_cast<CustomNodeData>(data);
        if (customData)
        {
            fullValueStr = customData->toString();
            valueStr = fullValueStr; // Initially set to full string

            // --- Handle long strings ---
            // Elide text if too long (alternative to word wrap)
            QFontMetrics fm(table->font());
            int availableWidth = table->columnWidth(col) - 10; // Estimate available width
            if (availableWidth > 20)
            {
                // Only elide if width is somewhat reasonable
                valueStr = fm.elidedText(fullValueStr, Qt::ElideRight, availableWidth);
            }
        }
        else
        {
            // Data exists but is not CustomNodeData, show type perhaps?
            valueStr = tr("<Data of type: %1>").arg(data->type().name); // “<类型数据：...>”
            fullValueStr = valueStr;
        }
    }

    // Use QLabel for word wrap and tooltips
    QLabel* valueLabel = new QLabel(valueStr);
    valueLabel->setWordWrap(true);
    valueLabel->setToolTip(fullValueStr); // Set full text as tooltip
    valueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::LinksAccessibleByMouse); // Allow selection
    valueLabel->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    table->setCellWidget(row, col, valueLabel); // Put label into the cell
}


void NodeInfoDialog::onSetInputValueClicked()
{
    QPushButton* button = qobject_cast<QPushButton*>(sender()); // Get the button that was clicked
    if (!button || !_stateAccessor.getModel()) return;

    bool ok;
    PortIndex portIndex = button->property("portIndex").toUInt(&ok); // Retrieve port index from property
    if (!ok || static_cast<size_t>(portIndex) >= _stateAccessor.getInputPorts().size())
    {
        qWarning() << "Could not get valid port index from button property.";
        return;
    }

    // Get current data (might be nullptr) and try to get initial text
    QString initialText;
    // Get reference to the shared_ptr
    const std::shared_ptr<QtNodes::NodeData>& dataPtr = _stateAccessor.getInputData().at(portIndex);
    if (dataPtr)
    {
        auto customData = std::dynamic_pointer_cast<CustomNodeData>(dataPtr);
        if (customData)
        {
            initialText = customData->toString();
        }
    }

    // Show the input dialog
    InputValueDialog valueDialog(initialText, this);
    if (valueDialog.exec() == QDialog::Accepted)
    {
        // User clicked OK
        QString newValueStr = valueDialog.getTextValue();
        BaseNodeDelegateModel* model = _stateAccessor.getModel(); // Get a pointer to the model.

        NodeDataType dataType = model->dataType(PortType::In, portIndex); // Get the required data type for the port.

        // 1. Attempt to create a new data instance of the target type.
        std::shared_ptr<QtNodes::NodeData> newDataInstance = DataTypeRegistry::instance().createDataInstance(
            dataType.id);

        if (!newDataInstance)
        {
            // If instance creation fails, show an error and exit.
            QMessageBox::critical(this, tr("Error"),
                                  tr("Failed to create data instance for type '%1'.").arg(dataType.name));
            return;
        }

        // 2. Cast the new generic NodeData instance to CustomNodeData to use fromString().
        std::shared_ptr<CustomNodeData> newCustomDataInstance = std::dynamic_pointer_cast<CustomNodeData>(
            newDataInstance);

        if (!newCustomDataInstance)
        {
            // If the created instance cannot be cast to CustomNodeData (i.e., it doesn't support string conversion),
            // show an error and exit. This might indicate an issue with the type registration or definition.
            QMessageBox::critical(this, tr("Error"),
                                  tr(
                                      "Created data instance for type '%1' does not support value input via string conversion.")
                                  .arg(dataType.name));
            return;
        }

        // 3. Try to parse the new string value into the newly created CustomNodeData instance.
        bool parsingSuccess = newCustomDataInstance->fromString(newValueStr);

        if (parsingSuccess)
        {
            // 4. If parsing was successful, call the model's setInData method
            //    to update the actual input data for the specified port.
            //    setInData will handle internal updates, signaling, undo/redo, etc.
            model->setInData(newDataInstance, portIndex); // Pass the successfully populated new instance.

            qDebug() << "Successfully set input data for port" << portIndex
                << "of type" << dataType.name << "with value '" << newValueStr << "' using setInData.";

            // Refresh the display in this dialog
            displayValueInCell(_inputTable, portIndex, InputTableCols::Value, dataPtr);
            _inputTable->resizeRowToContents(portIndex); // Adjust row height

            qDebug() << "Refreshing output table display after processInputs.";
            unsigned int outputCount = _stateAccessor.getModel()->nPorts(PortType::Out);
            if (_outputTable->rowCount() != outputCount)
            {
                // If the number of output ports somehow changed (unlikely here), rebuild table
                qWarning() << "Output port count changed unexpectedly during input set. Repopulating output table.";
                // This might involve calling a modified populateTables or a specific populateOutputTable function
                // For now, just ensure row count matches before updating cells
                _outputTable->setRowCount(outputCount);
                // (A full repopulation might be safer if structure could change)
            }

            // Iterate through output ports and update their value display
            for (unsigned int i = 0; i < outputCount; ++i)
            {
                // Ensure data vector has the corresponding entry
                std::shared_ptr<QtNodes::NodeData> outputData = nullptr;
                if (static_cast<size_t>(i) < _stateAccessor.getOutputData().size())
                {
                    outputData = _stateAccessor.getOutputData().at(i);
                }
                else
                {
                    qWarning() << "Output data vector size mismatch for port" << i;
                }
                // Update the cell content using the helper function
                displayValueInCell(_outputTable, i, OutputTableCols::Value, outputData);
            }
            _outputTable->resizeRowsToContents(); // Adjust output row heights
        }
        else
        {
            // If parsing failed, show a warning to the user.
            // The model's data remains unchanged as setInData was not called.
            QMessageBox::warning(this, tr("Parsing Error"),
                                 tr(
                                     "Could not parse the input string '%1' for data type '%2'. Please ensure the format is correct.")
                                 .arg(newValueStr)
                                 .arg(dataType.name));
        }
    }
}

void NodeInfoDialog::onCaptionEdited(const QString& newCaption)
{
    if (_stateAccessor.getModel())
    {
        _stateAccessor.setCaption(newCaption);
        setWindowTitle(tr("Node Information: %1").arg(newCaption));
    }
}
