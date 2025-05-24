#pragma once

#include <QDockWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>

#include "view/node/BaseNodeDelegateModel.h"

// 前向声明
class QLabel;

class NodePropertyEditor : public QDockWidget {
	Q_OBJECT

public:
	explicit NodePropertyEditor(const QString &title = "Node Properties", QWidget *parent = nullptr);
	~NodePropertyEditor();

	void setNodeModel(BaseNodeDelegateModel* model);
	BaseNodeDelegateModel* getNodeModel() const;

private slots:
	void onItemDoubleClicked(QTreeWidgetItem *item, int column);

private:
	void setupUi();
	void populateTree(); // 用来构建固定的树结构
	void updateWindowTitle(); // 根据模型更新窗口标题

	QTreeWidget *m_treeWidget;
	BaseNodeDelegateModel *m_currentNodeModel;

	// 存储树项目的引用，方便查找
	QTreeWidgetItem *m_craneMeshingItem;
	QTreeWidgetItem *m_taskInputItem;
	QTreeWidgetItem *m_taskOutputItem;
	QTreeWidgetItem *m_auxiliaryInputItem;
	QTreeWidgetItem *m_othersItem;
};