#pragma once

#include <QDockWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QStackedWidget>
#include <QLabel>

#include "view/node/BaseNodeDelegateModel.h"
#include "view/feature/NodeStateAccessor.hpp"

// Forward declarations of our new widgets
class NodeDataEditWidget;
class NodeCaptionEditWidget;

// A custom tree widget item to store port info directly
class PortTreeWidgetItem : public QTreeWidgetItem {
public:
    enum ItemType {
        NodeCaptionType = QTreeWidgetItem::UserType + 1,
        InputPortType,
        OutputPortType,
        AuxiliaryFileType,
        OthersType,
        GroupType // For items like "task input", "task output"
    };

    PortTreeWidgetItem(QTreeWidget *parent, ItemType type, int portIndex = -1)
        : QTreeWidgetItem(parent), m_itemType(type), m_portIndex(portIndex) {}

    PortTreeWidgetItem(QTreeWidgetItem *parent, ItemType type, int portIndex = -1)
        : QTreeWidgetItem(parent), m_itemType(type), m_portIndex(portIndex) {}

    ItemType itemType() const { return m_itemType; }
    int portIndex() const { return m_portIndex; }

private:
    ItemType m_itemType;
    int m_portIndex; // Used for input/output ports
};

class NodePropertyEditor : public QDockWidget {
    Q_OBJECT

public:
    explicit NodePropertyEditor(QWidget *parent = nullptr);
    ~NodePropertyEditor();

    void setNodeModel(BaseNodeDelegateModel* model);
    BaseNodeDelegateModel* getNodeModel() const;

private slots:
    void onItemDoubleClicked(QTreeWidgetItem *item, int column);
    void onNodeCaptionChanged(const QString& newCaption);
    void onNodeDataValueEdited();
    void onDetailPanelClosed();

private:
    void setupUi();
    void populateFixedTreeStructure();
    void updateDynamicTreeContent();
    void clearDynamicTreeContent();

    QTreeWidget *m_treeWidget;
    QStackedWidget *m_detailStackedWidget;
    NodeDataEditWidget *m_nodeDataEditWidget;
    NodeCaptionEditWidget *m_captionEditWidget;

    BaseNodeDelegateModel *m_currentNodeModel;
    NodeStateAccessor m_nodeStateAccessor;

    // Fixed tree items (now custom types)
    PortTreeWidgetItem *m_nodeCaptionItem;
    PortTreeWidgetItem *m_taskInputGroupItem;
    PortTreeWidgetItem *m_taskOutputGroupItem;
    PortTreeWidgetItem *m_auxiliaryInputItem;
    PortTreeWidgetItem *m_othersItem;
};
