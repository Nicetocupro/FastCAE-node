#include "nodeItem.h"

namespace {
const std::string NodeItemType = "NodeItem";
const std::string NodeListItemType = "NodeListItem";
}

NodeItem::NodeItem()
    : ModelView::CompoundItem(NodeItemType)
{
    addProperty(P_NODE_NAME, "node_name")->setDisplayName("name");
    addProperty(P_NODE_ITEM, "node_item")->setDisplayName("item");
}

NodeListItem::NodeListItem()
    : ModelView::CompoundItem(NodeListItemType)
{
    registerTag(ModelView::TagInfo::universalTag(NODE_ITEMS, {NodeItemType}), true);
}