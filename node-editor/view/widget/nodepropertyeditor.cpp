#include "nodepropertyeditor.h"
#include <QVBoxLayout>
#include <QHeaderView>
#include <QDebug>
#include <QMessageBox> // 用于占位符弹窗

NodePropertyEditor::NodePropertyEditor(const QString &title, QWidget *parent)
    : QDockWidget(title, parent), m_currentNodeModel(nullptr) {
    setObjectName("NodePropertyEditorDock"); // 用于保存/恢复状态
    setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea | Qt::BottomDockWidgetArea | Qt::TopDockWidgetArea);
    setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);

    setupUi();
    populateTree(); // 初始化树结构

    connect(m_treeWidget, &QTreeWidget::itemDoubleClicked, this, &NodePropertyEditor::onItemDoubleClicked);
}

NodePropertyEditor::~NodePropertyEditor() {
    // m_currentNodeModel 的所有权不在此类，不由它删除
}

void NodePropertyEditor::setupUi() {
    QWidget *mainWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(mainWidget);
    layout->setContentsMargins(5, 5, 5, 5);

    m_treeWidget = new QTreeWidget(this);
    m_treeWidget->setHeaderHidden(true); // 可以隐藏头部，如果不需要 "属性" "值" 这样的列名
    // m_treeWidget->setColumnCount(1); // 如果只需要一列显示名称
    // m_treeWidget->header()->setSectionResizeMode(0, QHeaderView::Stretch); // 列宽自动适应

    layout->addWidget(m_treeWidget);
    mainWidget->setLayout(layout);
    setWidget(mainWidget); // QDockWidget 需要一个中心 widget
}

void NodePropertyEditor::populateTree() {
    m_treeWidget->clear(); // 清空现有项

    // Crane Meshing (Top Level)
    m_craneMeshingItem = new QTreeWidgetItem(m_treeWidget);
    m_craneMeshingItem->setText(0, "Crane Meshing");
    m_craneMeshingItem->setFlags(m_craneMeshingItem->flags() & ~Qt::ItemIsSelectable); // 不可选，仅作为父项

    // task input (Child of Crane Meshing)
    m_taskInputItem = new QTreeWidgetItem(m_craneMeshingItem);
    m_taskInputItem->setText(0, "task input");

    // task output (Child of Crane Meshing)
    m_taskOutputItem = new QTreeWidgetItem(m_craneMeshingItem);
    m_taskOutputItem->setText(0, "task output");

    m_craneMeshingItem->setExpanded(true); // 默认展开

    // Auxiliary Input File (Top Level)
    m_auxiliaryInputItem = new QTreeWidgetItem(m_treeWidget);
    m_auxiliaryInputItem->setText(0, "Auxiliary Input File");

    // Others (Top Level)
    m_othersItem = new QTreeWidgetItem(m_treeWidget);
    m_othersItem->setText(0, "Others");

    // 初始时禁用所有可交互项，直到设置了有效的 model
    m_taskInputItem->setDisabled(true);
    m_taskOutputItem->setDisabled(true);
    m_auxiliaryInputItem->setDisabled(true);
    m_othersItem->setDisabled(true);
}


void NodePropertyEditor::setNodeModel(BaseNodeDelegateModel *model) {
    m_currentNodeModel = model;
    updateWindowTitle();

    bool modelIsValid = (m_currentNodeModel != nullptr);

    // 根据模型是否有效来启用/禁用树项目
    m_taskInputItem->setDisabled(!modelIsValid);
    m_taskOutputItem->setDisabled(!modelIsValid);
    m_auxiliaryInputItem->setDisabled(!modelIsValid);
    m_othersItem->setDisabled(!modelIsValid);

    if (modelIsValid) {
        // 如果需要，可以在这里从模型加载特定数据并更新树的显示内容
        // 例如：m_someLabel->setText(m_currentNodeModel->getSomeProperty());
        qDebug() << "NodePropertyEditor: Model set to" << m_currentNodeModel->name();
    } else {
        qDebug() << "NodePropertyEditor: Model set to nullptr.";
    }
    // 可以在这里刷新树的内容，如果内容是动态的
    // m_treeWidget->clear(); populateTree(); // 简单粗暴的方式
    // 或者更精细地更新特定项
}

BaseNodeDelegateModel* NodePropertyEditor::getNodeModel() const {
    return m_currentNodeModel;
}

void NodePropertyEditor::updateWindowTitle() {
    if (m_currentNodeModel) {
        setWindowTitle("Properties: " + m_currentNodeModel->name());
    } else {
        setWindowTitle("Node Properties");
    }
}


void NodePropertyEditor::onItemDoubleClicked(QTreeWidgetItem *item, int column) {
    Q_UNUSED(column);

    if (!m_currentNodeModel) {
        qDebug("NodePropertyEditor: No current node model to interact with.");
        // 可以选择弹出一个提示信息
        // QMessageBox::information(this, "Info", "No node selected or model available.");
        return;
    }

    if (item == m_taskInputItem) {
        qDebug("NodePropertyEditor: 'task input' double-clicked.");

    } else if (item == m_taskOutputItem) {
        qDebug("NodePropertyEditor: 'task output' double-clicked.");

    } else if (item == m_auxiliaryInputItem) {
        qDebug("NodePropertyEditor: 'Auxiliary Input File' double-clicked.");

    } else if (item == m_othersItem) {
        qDebug("NodePropertyEditor: 'Others' double-clicked.");

    }
}
