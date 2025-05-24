#include "nodeinfo.h"

#include <qmenu.h>
#include <qevent.h>

NodeInfo::NodeInfo(QWidget* parent)
	: QTreeWidget(parent)
{
	setHeaderHidden(true);
	setExpandsOnDoubleClick(false);
	setEditTriggers(QTreeWidget::DoubleClicked);

	connect(this, &NodeInfo::nodeUpdate, [=](QString node_name, QJsonArray input, QJsonArray output) {
		clear();
		auto item1 = new QTreeWidgetItem(this, QStringList(node_name));
		item1->setFlags(item1->flags() | Qt::ItemIsEditable);
		auto item11 = new QTreeWidgetItem(item1, QStringList(QStringLiteral("输入端口")));
		auto item12 = new QTreeWidgetItem(item1, QStringList(QStringLiteral("输出端口")));
		for (const QJsonValue value : input) {
			if (value.isObject()) {
				QJsonObject object = value.toObject();
				auto temp = new QTreeWidgetItem(item11, QStringList(value["name"].toString()));
				temp->setFlags(temp->flags() | Qt::ItemIsEditable);
			}
		}
		for (const QJsonValue value : output) {
			if (value.isObject()) {
				QJsonObject object = value.toObject();
				auto temp = new QTreeWidgetItem(item12, QStringList(value["name"].toString()));
				temp->setFlags(temp->flags() | Qt::ItemIsEditable);
			}
		}
		expandAll();
		});
}

NodeInfo::~NodeInfo()
{}

void NodeInfo::contextMenuEvent(QContextMenuEvent* event)
{
	auto item = itemAt(event->pos());
	if (!item || (item->parent() && item->childCount())) return;

	auto menu = new QMenu(this);
	auto rename_action = menu->addAction(QStringLiteral("重命名"));
	menu->addSeparator();
	if (!item->parent()) {
		auto add_input_port_action = menu->addAction(QStringLiteral("添加输入端口"));
		auto add_output_port_action = menu->addAction(QStringLiteral("添加输出端口"));
		auto operate_menu = menu->addMenu(QStringLiteral("切换运算逻辑"));
		auto operate_action_1 = operate_menu->addAction(QStringLiteral("加法运算"));
		auto operate_action_2 = operate_menu->addAction(QStringLiteral("减法运算"));
		auto operate_action_3 = operate_menu->addAction(QStringLiteral("乘法运算"));
		auto operate_action_4 = operate_menu->addAction(QStringLiteral("除法运算"));

		connect(add_input_port_action, &QAction::triggered, [=]() {
			auto item11 = item->child(0);
			QString temp_name = QStringLiteral("新增端口") + QString(item11->childCount());
			auto temp = new QTreeWidgetItem(item11, QStringList(temp_name));
			temp->setFlags(temp->flags() | Qt::ItemIsEditable);
			editItem(temp);
			});
		connect(add_output_port_action, &QAction::triggered, [=]() {
			auto item12 = item->child(1);
			QString temp_name = QStringLiteral("新增端口") + QString(item12->childCount());
			auto temp = new QTreeWidgetItem(item12, QStringList(temp_name));
			temp->setFlags(temp->flags() | Qt::ItemIsEditable);
			editItem(temp);
			});
	}
	else if (!item->childCount()) {
		auto data_menu = menu->addMenu(QStringLiteral("数据类型"));
		auto data_action_1 = data_menu->addAction(QStringLiteral("文本"));
		auto data_action_2 = data_menu->addAction(QStringLiteral("数值"));
		auto data_action_3 = data_menu->addAction(QStringLiteral("文件"));
	}

	connect(rename_action, &QAction::triggered, [=]() {
		this->editItem(item);
		});
	menu->exec(event->globalPos());
}

void NodeInfo::mousePressEvent(QMouseEvent* event)
{
	QPoint pos = event->pos();
	QModelIndex index = indexAt(pos);
	if (index.isValid() && isExpanded(index)) {
		return;
	}
	QTreeWidget::mousePressEvent(event);
}
