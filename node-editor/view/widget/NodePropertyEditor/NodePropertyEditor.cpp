#include "nodepropertyeditor.h"
#include <QVBoxLayout>
#include <QDebug>

#include "NodeDataEditWidget.h"
#include "NodeCaptionEditWidget.h"
#include "viewmodel/registry/DataTypeRegistry.h"
#include "model/CustomNodeData.h"
#include "view/feature/NodeStateAccessor.hpp"

NodePropertyEditor::NodePropertyEditor(QWidget *parent)
    : QDockWidget("Node Properties", parent),
      m_currentNodeModel(nullptr)
{
    setObjectName("NodePropertyEditorDock");
    setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
    setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);

    setupUi();
    populateFixedTreeStructure();

    connect(m_treeWidget, &QTreeWidget::itemDoubleClicked, this, &NodePropertyEditor::onItemDoubleClicked);
}

NodePropertyEditor::~NodePropertyEditor() {
    // Ownership of m_currentNodeModel is not handled here.
    // Child widgets are managed by their parent QDockWidget/QStackedWidget.
}

void NodePropertyEditor::setupUi() {
    QWidget *mainWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainWidget);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(5);

    m_treeWidget = new QTreeWidget(this);
    m_treeWidget->setHeaderHidden(true);

    mainLayout->addWidget(m_treeWidget, 1);

    m_detailStackedWidget = new QStackedWidget(this);

    m_captionEditWidget = new NodeCaptionEditWidget(this);
    m_detailStackedWidget->addWidget(m_captionEditWidget);
    connect(m_captionEditWidget, &NodeCaptionEditWidget::captionEdited, this, &NodePropertyEditor::onNodeCaptionChanged);
    connect(m_captionEditWidget, &NodeCaptionEditWidget::closed, this, &NodePropertyEditor::onDetailPanelClosed);

    m_nodeDataEditWidget = new NodeDataEditWidget(this);
    m_detailStackedWidget->addWidget(m_nodeDataEditWidget);
    connect(m_nodeDataEditWidget, &NodeDataEditWidget::valueChanged, this, &NodePropertyEditor::onNodeDataValueEdited);
    connect(m_nodeDataEditWidget, &NodeDataEditWidget::closed, this, &NodePropertyEditor::onDetailPanelClosed);

    mainLayout->addWidget(m_detailStackedWidget, 0);

    m_detailStackedWidget->hide();

    mainWidget->setLayout(mainLayout);
    setWidget(mainWidget);
}

void NodePropertyEditor::populateFixedTreeStructure() {
    m_treeWidget->clear();

    m_nodeCaptionItem = new PortTreeWidgetItem(m_treeWidget, PortTreeWidgetItem::NodeCaptionType);
    m_nodeCaptionItem->setText(0, "Node Title (No Node Selected)");
    m_nodeCaptionItem->setFlags(m_nodeCaptionItem->flags() & ~Qt::ItemIsEditable);

    m_taskInputGroupItem = new PortTreeWidgetItem(m_nodeCaptionItem, PortTreeWidgetItem::GroupType);
    m_taskInputGroupItem->setText(0, "task input");
    m_taskInputGroupItem->setFlags(m_taskInputGroupItem->flags() & ~Qt::ItemIsSelectable);
    m_taskInputGroupItem->setExpanded(true);

    m_taskOutputGroupItem = new PortTreeWidgetItem(m_nodeCaptionItem, PortTreeWidgetItem::GroupType);
    m_taskOutputGroupItem->setText(0, "task output");
    m_taskOutputGroupItem->setFlags(m_taskOutputGroupItem->flags() & ~Qt::ItemIsSelectable);
    m_taskOutputGroupItem->setExpanded(true);

    m_auxiliaryInputItem = new PortTreeWidgetItem(m_treeWidget, PortTreeWidgetItem::AuxiliaryFileType);
    m_auxiliaryInputItem->setText(0, "Auxiliary Input File");
    m_auxiliaryInputItem->setFlags(m_auxiliaryInputItem->flags() & ~Qt::ItemIsEditable);

    m_othersItem = new PortTreeWidgetItem(m_treeWidget, PortTreeWidgetItem::OthersType);
    m_othersItem->setText(0, "Others");
    m_othersItem->setFlags(m_othersItem->flags() & ~Qt::ItemIsEditable);

    m_nodeCaptionItem->setDisabled(true);
    m_taskInputGroupItem->setDisabled(true);
    m_taskOutputGroupItem->setDisabled(true);
    m_auxiliaryInputItem->setDisabled(true);
    m_othersItem->setDisabled(true);
}

void NodePropertyEditor::clearDynamicTreeContent() {
    while (m_taskInputGroupItem->childCount() > 0) {
        delete m_taskInputGroupItem->takeChild(0);
    }
    while (m_taskOutputGroupItem->childCount() > 0) {
        delete m_taskOutputGroupItem->takeChild(0);
    }
}

void NodePropertyEditor::updateDynamicTreeContent() {
    clearDynamicTreeContent();

    if (!m_currentNodeModel) {
        m_nodeCaptionItem->setText(0, "Node Title (No Node Selected)");
        return;
    }

    m_nodeCaptionItem->setText(0, m_currentNodeModel->caption());

    // Create a temporary NodeStateAccessor for read-only access here
    NodeStateAccessor tempAccessor(m_currentNodeModel);

    // Populate Input Ports
    unsigned int inputCount = m_currentNodeModel->nPorts(QtNodes::PortType::In);
    for (unsigned int i = 0; i < inputCount; ++i) {
        if (static_cast<size_t>(i) >= tempAccessor.getInputPorts().size()) continue;
        const PortInfo& portInfo = tempAccessor.getInputPorts().at(i);

        PortTreeWidgetItem *portItem = new PortTreeWidgetItem(m_taskInputGroupItem, PortTreeWidgetItem::InputPortType, i);
        portItem->setText(0, QString("%1 (%2)").arg(portInfo.name).arg(portInfo.dataType.name));
        portItem->setFlags(portItem->flags() & ~Qt::ItemIsEditable);
    }

    // Populate Output Ports
    unsigned int outputCount = m_currentNodeModel->nPorts(QtNodes::PortType::Out);
    for (unsigned int i = 0; i < outputCount; ++i) {
        if (static_cast<size_t>(i) >= tempAccessor.getOutputPorts().size()) continue;
        const PortInfo& portInfo = tempAccessor.getOutputPorts().at(i);

        PortTreeWidgetItem *portItem = new PortTreeWidgetItem(m_taskOutputGroupItem, PortTreeWidgetItem::OutputPortType, i);
        portItem->setText(0, QString("%1 (%2)").arg(portInfo.name).arg(portInfo.dataType.name));
        portItem->setFlags(portItem->flags() & ~Qt::ItemIsEditable);
    }
}

void NodePropertyEditor::setNodeModel(BaseNodeDelegateModel *model) {
    m_currentNodeModel = model;

    bool modelIsValid = (m_currentNodeModel != nullptr);

    m_nodeCaptionItem->setDisabled(!modelIsValid);
    m_taskInputGroupItem->setDisabled(!modelIsValid);
    m_taskOutputGroupItem->setDisabled(!modelIsValid);
    m_auxiliaryInputItem->setDisabled(!modelIsValid);
    m_othersItem->setDisabled(!modelIsValid);

    updateDynamicTreeContent();

    m_detailStackedWidget->hide();

    // Pass the raw model pointer directly to child widgets
    m_captionEditWidget->setNodeModel(m_currentNodeModel);
    m_nodeDataEditWidget->setNodeData(m_currentNodeModel, QtNodes::PortType::None, -1);
}

BaseNodeDelegateModel* NodePropertyEditor::getNodeModel() const {
    return m_currentNodeModel;
}

void NodePropertyEditor::onItemDoubleClicked(QTreeWidgetItem *item, int column) {
    Q_UNUSED(column);

    if (!m_currentNodeModel || !item) {
        qDebug("NodePropertyEditor: No current node model or invalid item to interact with.");
        m_detailStackedWidget->hide();
        return;
    }

    PortTreeWidgetItem *pItem = dynamic_cast<PortTreeWidgetItem*>(item);
    if (!pItem) {
        qDebug() << "NodePropertyEditor: Double-clicked item is not a PortTreeWidgetItem.";
        m_detailStackedWidget->hide();
        return;
    }

    m_detailStackedWidget->show();

    switch (pItem->itemType()) {
        case PortTreeWidgetItem::NodeCaptionType: {
            qDebug("NodePropertyEditor: 'Node Title' double-clicked.");
            m_detailStackedWidget->setCurrentWidget(m_captionEditWidget);
            m_captionEditWidget->setNodeModel(m_currentNodeModel);
            break;
        }
        case PortTreeWidgetItem::InputPortType: {
            int portIndex = pItem->portIndex();
            qDebug() << "NodePropertyEditor: 'Input Port' double-clicked, index:" << portIndex;
            m_detailStackedWidget->setCurrentWidget(m_nodeDataEditWidget);
            m_nodeDataEditWidget->setNodeData(m_currentNodeModel, QtNodes::PortType::In, portIndex);
            break;
        }
        case PortTreeWidgetItem::OutputPortType: {
            int portIndex = pItem->portIndex();
            qDebug() << "NodePropertyEditor: 'Output Port' double-clicked, index:" << portIndex;
            m_detailStackedWidget->setCurrentWidget(m_nodeDataEditWidget);
            m_nodeDataEditWidget->setNodeData(m_currentNodeModel, QtNodes::PortType::Out, portIndex);
            break;
        }
        case PortTreeWidgetItem::AuxiliaryFileType: {
            qDebug("NodePropertyEditor: 'Auxiliary Input File' double-clicked. (No action implemented)");
            m_detailStackedWidget->hide();
            break;
        }
        case PortTreeWidgetItem::OthersType: {
            qDebug("NodePropertyEditor: 'Others' double-clicked. (No action implemented)");
            m_detailStackedWidget->hide();
            break;
        }
        case PortTreeWidgetItem::GroupType: {
            qDebug() << "NodePropertyEditor: Group item double-clicked.";
            m_detailStackedWidget->hide();
            break;
        }
        default: {
            qDebug() << "NodePropertyEditor: Unknown item type double-clicked.";
            m_detailStackedWidget->hide();
            break;
        }
    }
}

void NodePropertyEditor::onNodeCaptionChanged(const QString& newCaption) {
    if (m_currentNodeModel) {
        m_nodeCaptionItem->setText(0, newCaption);
        qDebug() << "NodePropertyEditor: Node caption updated to:" << newCaption;
    }
}

void NodePropertyEditor::onNodeDataValueEdited() {
    if (m_currentNodeModel && m_nodeDataEditWidget->portType() == QtNodes::PortType::In) {
        qDebug() << "NodePropertyEditor: Input node data value changed, refreshing currently displayed data.";
        if (m_detailStackedWidget->isVisible() && m_detailStackedWidget->currentWidget() == m_nodeDataEditWidget) {
            // Child widget will use its stored model pointer to refresh.
            // No need to pass it again here.
            // m_nodeDataEditWidget->setNodeData(m_currentNodeModel, m_nodeDataEditWidget->portType(), m_nodeDataEditWidget->portIndex());
        }
    }
}

void NodePropertyEditor::onDetailPanelClosed() {
    qDebug() << "NodePropertyEditor: Detail panel closed, hiding the detail area.";
    m_detailStackedWidget->hide();
}
