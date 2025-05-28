#include "NodeDataEditWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QDebug>
#include <QSpacerItem>
#include <QIcon>
#include <QStyle>
#include <QApplication>

#include "view/type/CustomNodeData.h"
#include "view/registry/DataTypeRegistry.h"

NodeDataEditWidget::NodeDataEditWidget(QWidget *parent)
    : QWidget(parent),
      m_nodeStateAccessor(nullptr),
      m_currentPortType(QtNodes::PortType::None),
      m_currentPortIndex(-1)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);

    // Header Layout with title and close button
    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *headerLabel = new QLabel(tr("<b>Node Data Properties</b>"));
    headerLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    headerLayout->addWidget(headerLabel, 1);

    m_closeToolButton = new QToolButton(this);
    QIcon closeIcon = QApplication::style()->standardIcon(QStyle::SP_TitleBarCloseButton);
    m_closeToolButton->setIcon(closeIcon);
    m_closeToolButton->setToolTip(tr("Close properties panel"));
    m_closeToolButton->setFixedSize(24, 24);
    m_closeToolButton->setAutoRaise(true);

    m_closeToolButton->setStyleSheet(
        "QToolButton { border: none; background-color: transparent; padding: 2px; }"
        "QToolButton:hover { background-color: #e81123; border-radius: 3px; }"
        "QToolButton:pressed { background-color: #f1707a; }"
        "QToolButton:disabled { opacity: 0.5; }"
    );

    connect(m_closeToolButton, &QToolButton::clicked, this, &NodeDataEditWidget::onCloseButtonClicked);
    headerLayout->addWidget(m_closeToolButton);

    mainLayout->addLayout(headerLayout);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);

    m_dataNameLabel = new QLabel();
    m_dataTypeLabel = new QLabel();
    m_connectionCountLabel = new QLabel();

    formLayout->addRow(tr("Name:"), m_dataNameLabel);
    formLayout->addRow(tr("Type:"), m_dataTypeLabel);
    formLayout->addRow(tr("Connections:"), m_connectionCountLabel);

    // Value Display and Edit Button
    m_displayValueLabel = new QLabel(); // Label for displaying value
    m_displayValueLabel->setWordWrap(true);
    m_displayValueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::LinksAccessibleByMouse); // Allow selection
    m_editButton = new QPushButton(tr("Edit...")); // Edit button
    connect(m_editButton, &QPushButton::clicked, this, &NodeDataEditWidget::onEditButtonClicked);

    QHBoxLayout *valueRowLayout = new QHBoxLayout(); // Layout to combine label and button
    valueRowLayout->addWidget(m_displayValueLabel, 1); // Label takes more space
    valueRowLayout->addWidget(m_editButton); // Button on the right

    formLayout->addRow(tr("Value:"), valueRowLayout); // Add combined layout to form

    mainLayout->addLayout(formLayout);

    mainLayout->addStretch();

    clear(); // Call clear initially to set up default state
}

void NodeDataEditWidget::setNodeData(NodeStateAccessor* accessor, QtNodes::PortType type, QtNodes::PortIndex index) {
    m_nodeStateAccessor = accessor;
    m_currentPortType = type;
    m_currentPortIndex = index;

    refreshDisplay();
}

// All methods belonging to the class need their scope updated
void NodeDataEditWidget::refreshDisplay() {
    if (!m_nodeStateAccessor || m_currentPortIndex == -1) {
        clear(); // Reset display
        return;
    }

    const BaseNodeDelegateModel* model = m_nodeStateAccessor->getModel();
    if (!model) {
        clear();
        return;
    }

    PortInfo portInfo;
    std::shared_ptr<QtNodes::NodeData> portData;
    bool isInput = (m_currentPortType == QtNodes::PortType::In);

    if (isInput) {
        if (static_cast<size_t>(m_currentPortIndex) < m_nodeStateAccessor->getInputPorts().size()) {
            portInfo = m_nodeStateAccessor->getInputPorts().at(m_currentPortIndex);
        }
        if (static_cast<size_t>(m_currentPortIndex) < m_nodeStateAccessor->getInputData().size()) {
            portData = m_nodeStateAccessor->getInputData().at(m_currentPortIndex);
        }
    } else { // Output
        if (static_cast<size_t>(m_currentPortIndex) < m_nodeStateAccessor->getOutputPorts().size()) {
            portInfo = m_nodeStateAccessor->getOutputPorts().at(m_currentPortIndex);
        }
        if (static_cast<size_t>(m_currentPortIndex) < m_nodeStateAccessor->getOutputData().size()) {
            portData = m_nodeStateAccessor->getOutputData().at(m_currentPortIndex);
        }
    }

    m_dataNameLabel->setText(portInfo.name);
    m_dataTypeLabel->setText(portInfo.dataType.name);
    m_connectionCountLabel->setText(QString::number(portInfo.connectionCount));

    displayValueInLabel(portData, portInfo.dataType); // Use the helper for label

    // Configure Edit button visibility and enabled state
    bool canEdit = isInput && (portInfo.connectionCount == 0);
    m_editButton->setVisible(isInput); // Only show edit button for input data (from ports)
    m_editButton->setEnabled(canEdit); // Only enable if it's an unconnected input port

    m_closeToolButton->setEnabled(true); // Enable close button if data is selected
}

// Helper to display data in a QLabel, handling long strings and nullptrs
void NodeDataEditWidget::displayValueInLabel(const std::shared_ptr<QtNodes::NodeData>& data, const NodeDataType& dataType) {
    QString valueStr = tr("<N/A>"); // Default if no data
    QString fullValueStr; // For tooltip

    if (data) {
        // Try casting to CustomNodeData to get string representation
        auto customData = std::dynamic_pointer_cast<CustomNodeData>(data);
        if (customData) {
            fullValueStr = customData->toString();
            valueStr = fullValueStr; // Initially set to full string

            // Elide text if too long
            QFontMetrics fm(m_displayValueLabel->font());
            int availableWidth = m_displayValueLabel->width() - 10; // Estimate available width
            if (availableWidth > 20) {
                valueStr = fm.elidedText(fullValueStr, Qt::ElideRight, availableWidth);
            }
        } else {
            // Data exists but is not CustomNodeData, show type perhaps?
            valueStr = tr("<Data of type: %1>").arg(data->type().name);
            fullValueStr = valueStr;
        }
    }

    m_displayValueLabel->setText(valueStr);
    m_displayValueLabel->setToolTip(fullValueStr); // Set full text as tooltip
}

// Slot for the "Edit" button
void NodeDataEditWidget::onEditButtonClicked() {
    if (!m_nodeStateAccessor || m_currentPortType != QtNodes::PortType::In || m_currentPortIndex == -1) {
        QMessageBox::warning(this, tr("Error"), tr("Invalid state for editing node data value."));
        return;
    }

    BaseNodeDelegateModel* model = m_nodeStateAccessor->getModel();
    if (!model) {
        QMessageBox::warning(this, tr("Error"), tr("Node model is not available."));
        return;
    }

    const PortInfo& portInfo = m_nodeStateAccessor->getInputPorts().at(m_currentPortIndex);
    if (portInfo.connectionCount > 0) {
        QMessageBox::warning(this, tr("Warning"), tr("Cannot edit value for connected input data."));
        return;
    }

    // Get current data (might be nullptr) and try to get initial text for the dialog
    QString initialText;
    std::shared_ptr<QtNodes::NodeData> currentDataPtr = m_nodeStateAccessor->getInputData().at(m_currentPortIndex);
    if (currentDataPtr) {
        if (auto customData = std::dynamic_pointer_cast<CustomNodeData>(currentDataPtr)) {
            initialText = customData->toString();
        }
    }

    InputValueDialog valueDialog(initialText, this);
    if (valueDialog.exec() == QDialog::Accepted) {
        QString newValueStr = valueDialog.getTextValue();
        NodeDataType dataType = model->dataType(QtNodes::PortType::In, m_currentPortIndex);

        // Only proceed if the value has actually changed
        if (newValueStr == initialText) {
            qDebug() << "NodeDataEditWidget: Value not changed by dialog, no update needed.";
            return;
        }

        std::shared_ptr<QtNodes::NodeData> newDataInstance = DataTypeRegistry::instance().createDataInstance(dataType.id);
        if (!newDataInstance) {
            QMessageBox::critical(this, tr("Error"), tr("Failed to create data instance for type '%1'.").arg(dataType.name));
            return;
        }

        std::shared_ptr<CustomNodeData> newCustomDataInstance = std::dynamic_pointer_cast<CustomNodeData>(newDataInstance);
        if (!newCustomDataInstance) {
            QMessageBox::critical(this, tr("Error"),
                                  tr("Created data instance for type '%1' does not support value input via string conversion.")
                                  .arg(dataType.name));
            return;
        }

        bool parsingSuccess = newCustomDataInstance->fromString(newValueStr);

        if (parsingSuccess) {
            model->setInData(newDataInstance, m_currentPortIndex);
            qDebug() << "NodeDataEditWidget: Successfully set input data for index" << m_currentPortIndex
                     << "of type" << dataType.name << "with value '" << newValueStr << "'.";
            refreshDisplay(); // Update display with new value and possibly outputs
            emit valueChanged(); // Signal that value has changed, NodePropertyEditor can react
        } else {
            QMessageBox::warning(this, tr("Parsing Error"),
                                 tr("Could not parse the input string '%1' for data type '%2'. Please ensure the format is correct.")
                                 .arg(newValueStr).arg(dataType.name));
        }
    }
}

void NodeDataEditWidget::clear() {
    m_dataNameLabel->setText(tr("<No Data Selected>"));
    m_dataTypeLabel->setText(tr("<N/A>"));
    m_connectionCountLabel->setText(tr("<N/A>"));
    m_displayValueLabel->setText(tr("<No Data>"));
    m_displayValueLabel->setToolTip("");

    m_editButton->setVisible(false);
    m_editButton->setEnabled(false);

    m_closeToolButton->setEnabled(false);

    m_nodeStateAccessor = nullptr;
    m_currentPortType = QtNodes::PortType::None;
    m_currentPortIndex = -1;
}

void NodeDataEditWidget::onCloseButtonClicked() {
    emit closed();
}
