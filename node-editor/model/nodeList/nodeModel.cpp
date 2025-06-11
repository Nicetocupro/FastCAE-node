#include "nodeModel.h"
#include "nodeItem.h"

NodeModel::NodeModel()
	: ModelView::SessionModel()
{
	registerItem<NodeItem>();
	registerItem<NodeListItem>();

	populateModel();
}

void NodeModel::appendItem(ModelView::SessionItem* item, std::string& name, std::string& itenName)
{
	auto newItem = insertItem<NodeItem>(item);
	newItem->setProperty(NodeItem::P_NODE_NAME, name);
	newItem->setProperty(NodeItem::P_NODE_ITEM, itenName);
}

void NodeModel::populateModel()
{
	insertItem<NodeListItem>();
}
