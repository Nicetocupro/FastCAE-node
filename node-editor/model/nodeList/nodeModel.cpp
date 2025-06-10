#include "nodeModel.h"
#include "nodeItem.h"

NodeModel::NodeModel()
	: ModelView::SessionModel()
{
	registerItem<NodeItem>();
	registerItem<NodeListItem>();
}

void SampleModel::appendItem(ModelView::SessionItem* item, QString name, QString itenName)
{
    auto item = insertItem<DemoItem>(item);
    item->setProperty(DemoItem::P_NODE_NAME, name);
    item->setProperty(DemoItem::P_NODE_ITEM, itenName);
}
