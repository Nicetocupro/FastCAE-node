#include "nodepropertyeditor.h"
#include <QVBoxLayout>
#include <QDebug>

#include "NodeDataEditWidget.h"
#include "NodeCaptionEditWidget.h"
#include "view/registry/DataTypeRegistry.h"
#include "view/type/CustomNodeData.h"

NodePropertyEditor::NodePropertyEditor(QWidget *parent)
    : QDockWidget("Node Properties", parent),
      m_currentNodeModel(nullptr),
// TODO: avoid it !
      m_nodeStateAccessor((BaseNodeDelegateModel*) 1)
{
	// TODO: some better method ?
	BaseNodeDelegateModel::_propertyEditor = this;

    setObjectName("NodePropertyEditorDock");
    setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
    setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);

    setupUi();
    populateFixedTreeStructure();

    connect(m_treeWidget, &QTreeWidget::itemDoubleClicked, this, &NodePropertyEditor::onItemDoubleClicked);
}

NodePropertyEditor::~NodePropertyEditor() {
    // Ownership of m_currentNodeModel and m_nodeStateAccessor is not handled here.
    // Child widgets are managed by their parent QDockWidget/QStackedWidget.
}

void NodePropertyEditor::setupUi() {
    QWidget *mainWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainWidget); // Local variable now
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(5);

    m_treeWidget = new QTreeWidget(this);
    m_treeWidget->setHeaderHidden(true);

    mainLayout->addWidget(m_treeWidget, 1); // Give tree widget stretch factor of 1

    m_detailStackedWidget = new QStackedWidget(this);

    // Node Caption Edit Widget
    m_captionEditWidget = new NodeCaptionEditWidget(this);
    m_detailStackedWidget->addWidget(m_captionEditWidget); // Index 0 (since no empty page)
    connect(m_captionEditWidget, &NodeCaptionEditWidget::captionEdited, this, &NodePropertyEditor::onNodeCaptionChanged);
    connect(m_captionEditWidget, &NodeCaptionEditWidget::closed, this, &NodePropertyEditor::onDetailPanelClosed);

    // Node Data Edit Widget
    m_nodeDataEditWidget = new NodeDataEditWidget(this); // Renamed constructor call
    m_detailStackedWidget->addWidget(m_nodeDataEditWidget); // Index 1
    // Updated connections
    connect(m_nodeDataEditWidget, &NodeDataEditWidget::valueChanged, this, &NodePropertyEditor::onNodeDataValueEdited);
    connect(m_nodeDataEditWidget, &NodeDataEditWidget::closed, this, &NodePropertyEditor::onDetailPanelClosed);

    mainLayout->addWidget(m_detailStackedWidget, 0); // Give detail area stretch factor of 0

    // Initially hide the stacked widget completely
    m_detailStackedWidget->hide();

    mainWidget->setLayout(mainLayout);
    setWidget(mainWidget);
}

void NodePropertyEditor::populateFixedTreeStructure() {
    m_treeWidget->clear();

    // Node Caption (Top Level Item, representing the node itself)
    m_nodeCaptionItem = new PortTreeWidgetItem(m_treeWidget, PortTreeWidgetItem::NodeCaptionType);
    m_nodeCaptionItem->setText(0, "Node Title (No Node Selected)");
    m_nodeCaptionItem->setFlags(m_nodeCaptionItem->flags() & ~Qt::ItemIsEditable);

    // task input (Child of Node Caption Item)
    m_taskInputGroupItem = new PortTreeWidgetItem(m_nodeCaptionItem, PortTreeWidgetItem::GroupType);
    m_taskInputGroupItem->setText(0, "task input");
    m_taskInputGroupItem->setFlags(m_taskInputGroupItem->flags() & ~Qt::ItemIsSelectable);
    m_taskInputGroupItem->setExpanded(true);

    // task output (Child of Node Caption Item)
    m_taskOutputGroupItem = new PortTreeWidgetItem(m_nodeCaptionItem, PortTreeWidgetItem::GroupType);
    m_taskOutputGroupItem->setText(0, "task output");
    m_taskOutputGroupItem->setFlags(m_taskOutputGroupItem->flags() & ~Qt::ItemIsSelectable);
    m_taskOutputGroupItem->setExpanded(true);

    // Auxiliary Input File (Top Level)
    m_auxiliaryInputItem = new PortTreeWidgetItem(m_treeWidget, PortTreeWidgetItem::AuxiliaryFileType);
    m_auxiliaryInputItem->setText(0, "Auxiliary Input File");
    m_auxiliaryInputItem->setFlags(m_auxiliaryInputItem->flags() & ~Qt::ItemIsEditable);

    // Others (Top Level)
    m_othersItem = new PortTreeWidgetItem(m_treeWidget, PortTreeWidgetItem::OthersType);
    m_othersItem->setText(0, "Others");
    m_othersItem->setFlags(m_othersItem->flags() & ~Qt::ItemIsEditable);

    // Initially disable all interactive items until a model is set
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

    // Populate Input Ports
    unsigned int inputCount = m_nodeStateAccessor.getModel()->nPorts(QtNodes::PortType::In);
    for (unsigned int i = 0; i < inputCount; ++i) {
        if (static_cast<size_t>(i) >= m_nodeStateAccessor.getInputPorts().size()) continue;
        const PortInfo& portInfo = m_nodeStateAccessor.getInputPorts().at(i);

        PortTreeWidgetItem *portItem = new PortTreeWidgetItem(m_taskInputGroupItem, PortTreeWidgetItem::InputPortType, i);
        portItem->setText(0, QString("%1 (%2)").arg(portInfo.name).arg(portInfo.dataType.name));
        portItem->setFlags(portItem->flags() & ~Qt::ItemIsEditable);
    }

    // Populate Output Ports
    unsigned int outputCount = m_nodeStateAccessor.getModel()->nPorts(QtNodes::PortType::Out);
    for (unsigned int i = 0; i < outputCount; ++i) {
        if (static_cast<size_t>(i) >= m_nodeStateAccessor.getOutputPorts().size()) continue;
        const PortInfo& portInfo = m_nodeStateAccessor.getOutputPorts().at(i);

        PortTreeWidgetItem *portItem = new PortTreeWidgetItem(m_taskOutputGroupItem, PortTreeWidgetItem::OutputPortType, i);
        portItem->setText(0, QString("%1 (%2)").arg(portInfo.name).arg(portInfo.dataType.name));
        portItem->setFlags(portItem->flags() & ~Qt::ItemIsEditable);
    }
}

void NodePropertyEditor::setNodeModel(BaseNodeDelegateModel *model) {
    m_currentNodeModel = model;
    m_nodeStateAccessor.setModel(model);

    bool modelIsValid = (m_currentNodeModel != nullptr);

    m_nodeCaptionItem->setDisabled(!modelIsValid);
    m_taskInputGroupItem->setDisabled(!modelIsValid);
    m_taskOutputGroupItem->setDisabled(!modelIsValid);
    m_auxiliaryInputItem->setDisabled(!modelIsValid);
    m_othersItem->setDisabled(!modelIsValid);

    updateDynamicTreeContent();

    // Always hide the stacked widget when model changes (or no model selected)
    m_detailStackedWidget->hide();
}

BaseNodeDelegateModel* NodePropertyEditor::getNodeModel() const {
    return m_currentNodeModel;
}

void NodePropertyEditor::onItemDoubleClicked(QTreeWidgetItem *item, int column) {
    Q_UNUSED(column);

    if (!m_currentNodeModel || !item) {
        qDebug("NodePropertyEditor: No current node model or invalid item to interact with.");
        m_detailStackedWidget->hide(); // Hide if no model or invalid item
        return;
    }

    PortTreeWidgetItem *pItem = dynamic_cast<PortTreeWidgetItem*>(item);
    if (!pItem) {
        qDebug() << "NodePropertyEditor: Double-clicked item is not a PortTreeWidgetItem.";
        m_detailStackedWidget->hide(); // Hide if not custom item
        return;
    }

    // Assume we're showing it, then hide if it's a non-editor item type
    m_detailStackedWidget->show();

    switch (pItem->itemType()) {
        case PortTreeWidgetItem::NodeCaptionType: {
            qDebug("NodePropertyEditor: 'Node Title' double-clicked.");
            m_detailStackedWidget->setCurrentWidget(m_captionEditWidget);
            m_captionEditWidget->setNodeModel(&m_nodeStateAccessor);
            break;
        }
        case PortTreeWidgetItem::InputPortType: {
            int portIndex = pItem->portIndex();
            qDebug() << "NodePropertyEditor: 'Input Port' double-clicked, index:" << portIndex;
            m_detailStackedWidget->setCurrentWidget(m_nodeDataEditWidget); // Updated widget reference
            // Renamed method call from setPort to setNodeData
            m_nodeDataEditWidget->setNodeData(&m_nodeStateAccessor, QtNodes::PortType::In, portIndex);
            break;
        }
        case PortTreeWidgetItem::OutputPortType: {
            int portIndex = pItem->portIndex();
            qDebug() << "NodePropertyEditor: 'Output Port' double-clicked, index:" << portIndex;
            m_detailStackedWidget->setCurrentWidget(m_nodeDataEditWidget); // Updated widget reference
            // Renamed method call from setPort to setNodeData
            m_nodeDataEditWidget->setNodeData(&m_nodeStateAccessor, QtNodes::PortType::Out, portIndex);
            break;
        }
        case PortTreeWidgetItem::AuxiliaryFileType: {
            qDebug("NodePropertyEditor: 'Auxiliary Input File' double-clicked. (No action implemented)");
            m_detailStackedWidget->hide(); // Hide if no specific editor
            // QMessageBox::information(this, tr("Info"), tr("Auxiliary Input File properties not yet implemented."));
            break;
        }
        case PortTreeWidgetItem::OthersType: {
            qDebug("NodePropertyEditor: 'Others' double-clicked. (No action implemented)");
            m_detailStackedWidget->hide(); // Hide if no specific editor
            // QMessageBox::information(this, tr("Info"), tr("Other properties not yet implemented."));
            break;
        }
        case PortTreeWidgetItem::GroupType: {
            qDebug() << "NodePropertyEditor: Group item double-clicked.";
            m_detailStackedWidget->hide(); // Hide if no specific editor
            break;
        }
        default: {
            qDebug() << "NodePropertyEditor: Unknown item type double-clicked.";
            m_detailStackedWidget->hide(); // Hide if no specific editor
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

// Renamed slot from onPortValueEdited to onNodeDataValueEdited
void NodePropertyEditor::onNodeDataValueEdited() {
    // Updated debug message
    if (m_currentNodeModel && m_nodeDataEditWidget->portType() == QtNodes::PortType::In) {
        qDebug() << "NodePropertyEditor: Input node data value changed, refreshing currently displayed data.";
        // Check if the stacked widget is visible and the node data edit widget is the current one
        // before attempting to refresh its display, to avoid unnecessary operations.
        if (m_detailStackedWidget->isVisible() && m_detailStackedWidget->currentWidget() == m_nodeDataEditWidget) { // Updated widget reference
            // Re-set the node data in the NodeDataEditWidget to force a refresh of its display,
            // which will also update any output data that might have changed.
            // Renamed method call from setPort to setNodeData
            m_nodeDataEditWidget->setNodeData(&m_nodeStateAccessor, m_nodeDataEditWidget->portType(), m_nodeDataEditWidget->portIndex());
        }
    }
}

void NodePropertyEditor::onDetailPanelClosed() {
    qDebug() << "NodePropertyEditor: Detail panel closed, hiding the detail area.";
    m_detailStackedWidget->hide(); // Completely hide the stacked widget
}
