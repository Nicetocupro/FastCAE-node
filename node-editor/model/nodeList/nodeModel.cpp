#include "nodeModel.h"
#include "nodeItem.h"

NodeModel::NodeModel()
	: ModelView::SessionModel()
{
	registerItem<NodeItem>();
	registerItem<NodeListItem>();
}

void NodeModel::appendItem(ModelView::SessionItem* item, QString name, QString itenName)
{
	auto newItem = insertItem<NodeItem>(item);
	newItem->setProperty(NodeItem::P_NODE_NAME, name);
	newItem->setProperty(NodeItem::P_NODE_ITEM, itenName);
}
