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

#include "model/CustomNodeData.h"
#include "view/dialog/InputValueDialog.h"
#include "viewmodel/registry/DataTypeRegistry.h"
#include "view/feature/NodeStateAccessor.hpp"

NodeDataEditWidget::NodeDataEditWidget(QWidget *parent)
    : QWidget(parent),
      m_currentNodeModel(nullptr),
      m_currentPortType(QtNodes::PortType::None),
      m_currentPortIndex(-1)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);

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

    m_displayValueLabel = new QLabel();
    m_displayValueLabel->setWordWrap(true);
    m_displayValueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::LinksAccessibleByMouse);
    m_editButton = new QPushButton(tr("Edit..."));
    connect(m_editButton, &QPushButton::clicked, this, &NodeDataEditWidget::onEditButtonClicked);

    QHBoxLayout *valueRowLayout = new QHBoxLayout();
    valueRowLayout->addWidget(m_displayValueLabel, 1);
    valueRowLayout->addWidget(m_editButton);

    formLayout->addRow(tr("Value:"), valueRowLayout);

    mainLayout->addLayout(formLayout);

    mainLayout->addStretch();

    clear();
}

void NodeDataEditWidget::setNodeData(BaseNodeDelegateModel* model, QtNodes::PortType type, QtNodes::PortIndex index) {
    // Disconnect from the previous model's dataUpdated signal if connected
    if (m_currentNodeModel) {
        disconnect(m_currentNodeModel, &BaseNodeDelegateModel::dataUpdated,
                   this, &NodeDataEditWidget::onNodeDataUpdated);
    }

    m_currentNodeModel = model;
    m_currentPortType = type;
    m_currentPortIndex = index;

    // Connect to the new model's dataUpdated signal if valid
    if (m_currentNodeModel) {
        connect(m_currentNodeModel, &BaseNodeDelegateModel::dataUpdated,
                this, &NodeDataEditWidget::onNodeDataUpdated);
    }

    refreshDisplay();
}

void NodeDataEditWidget::refreshDisplay() {
    if (!m_currentNodeModel || m_currentPortIndex == -1) {
        clear();
        return;
    }

    NodeStateAccessor tempAccessor(m_currentNodeModel);

    PortInfo portInfo;
    std::shared_ptr<QtNodes::NodeData> portData;
    bool isInput = (m_currentPortType == QtNodes::PortType::In);

    if (isInput) {
        if (static_cast<size_t>(m_currentPortIndex) < tempAccessor.getInputPorts().size()) {
            portInfo = tempAccessor.getInputPorts().at(m_currentPortIndex);
        }
        if (static_cast<size_t>(m_currentPortIndex) < tempAccessor.getInputData().size()) {
            portData = tempAccessor.getInputData().at(m_currentPortIndex);
        }
    } else { // Output
        if (static_cast<size_t>(m_currentPortIndex) < tempAccessor.getOutputPorts().size()) {
            portInfo = tempAccessor.getOutputPorts().at(m_currentPortIndex);
        }
        if (static_cast<size_t>(m_currentPortIndex) < tempAccessor.getOutputData().size()) {
            portData = tempAccessor.getOutputData().at(m_currentPortIndex);
        }
    }

    m_dataNameLabel->setText(portInfo.name);
    m_dataTypeLabel->setText(portInfo.dataType.name);
    m_connectionCountLabel->setText(QString::number(portInfo.connectionCount));

    displayValueInLabel(portData, portInfo.dataType);

    bool canEdit = isInput && (portInfo.connectionCount == 0);
    m_editButton->setVisible(isInput);
    m_editButton->setEnabled(canEdit);

    m_closeToolButton->setEnabled(true);
}

void NodeDataEditWidget::displayValueInLabel(const std::shared_ptr<QtNodes::NodeData>& data, const NodeDataType& dataType) {
    QString valueStr = tr("<N/A>");
    QString fullValueStr;

    if (data) {
        auto customData = std::dynamic_pointer_cast<CustomNodeData>(data);
        if (customData) {
            fullValueStr = customData->toString();
            valueStr = fullValueStr;

            QFontMetrics fm(m_displayValueLabel->font());
            int availableWidth = m_displayValueLabel->width() - 10;
            if (availableWidth > 20) {
                valueStr = fm.elidedText(fullValueStr, Qt::ElideRight, availableWidth);
            }
        } else {
            valueStr = tr("<Data of type: %1>").arg(data->type().name);
            fullValueStr = valueStr;
        }
    }

    m_displayValueLabel->setText(valueStr);
    m_displayValueLabel->setToolTip(fullValueStr);
}

void NodeDataEditWidget::onEditButtonClicked() {
    if (!m_currentNodeModel || m_currentPortType != QtNodes::PortType::In || m_currentPortIndex == -1) {
        QMessageBox::warning(this, tr("Error"), tr("Invalid state for editing node data value."));
        return;
    }

    NodeStateAccessor tempAccessor(m_currentNodeModel);

    const PortInfo& portInfo = tempAccessor.getInputPorts().at(m_currentPortIndex);
    if (portInfo.connectionCount > 0) {
        QMessageBox::warning(this, tr("Warning"), tr("Cannot edit value for connected input data."));
        return;
    }

    QString initialText;
    std::shared_ptr<QtNodes::NodeData> currentDataPtr = tempAccessor.getInputData().at(m_currentPortIndex);
    if (currentDataPtr) {
        if (auto customData = std::dynamic_pointer_cast<CustomNodeData>(currentDataPtr)) {
            initialText = customData->toString();
        }
    }

    InputValueDialog valueDialog(initialText, this);
    if (valueDialog.exec() == QDialog::Accepted) {
        QString newValueStr = valueDialog.getTextValue();
        NodeDataType dataType = m_currentNodeModel->dataType(QtNodes::PortType::In, m_currentPortIndex);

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
            m_currentNodeModel->setInData(newDataInstance, m_currentPortIndex);
            qDebug() << "NodeDataEditWidget: Successfully set input data for index" << m_currentPortIndex
                     << "of type" << dataType.name << "with value '" << newValueStr << "'.";
            refreshDisplay();
            emit valueChanged();
        } else {
            QMessageBox::warning(this, tr("Parsing Error"),
                                 tr("Could not parse the input string '%1' for data type '%2'. Please ensure the format is correct.")
                                 .arg(newValueStr).arg(dataType.name));
        }
    }
}

void NodeDataEditWidget::clear() {
    // Disconnect from the previous model's dataUpdated signal when clearing
    if (m_currentNodeModel) {
        disconnect(m_currentNodeModel, &BaseNodeDelegateModel::dataUpdated,
                   this, &NodeDataEditWidget::onNodeDataUpdated);
    }

    m_dataNameLabel->setText(tr("<No Data Selected>"));
    m_dataTypeLabel->setText(tr("<N/A>"));
    m_connectionCountLabel->setText(tr("<N/A>"));
    m_displayValueLabel->setText(tr("<No Data>"));
    m_displayValueLabel->setToolTip("");

    m_editButton->setVisible(false);
    m_editButton->setEnabled(false);

    m_closeToolButton->setEnabled(false);

    m_currentNodeModel = nullptr;
    m_currentPortType = QtNodes::PortType::None;
    m_currentPortIndex = -1;
}

void NodeDataEditWidget::onCloseButtonClicked() {
    emit closed();
}

void NodeDataEditWidget::onNodeDataUpdated(QtNodes::PortIndex index) {
    if (m_currentNodeModel && m_currentPortIndex == index &&
        (m_currentPortType == QtNodes::PortType::Out || m_currentPortType == QtNodes::PortType::In))
    {
        qDebug() << "NodeDataEditWidget: Detected update for currently displayed port" << index << ". Refreshing display.";
        refreshDisplay();
    } else {
        qDebug() << "NodeDataEditWidget: Data updated for port" << index << ", but not the currently displayed port.";
    }
}
