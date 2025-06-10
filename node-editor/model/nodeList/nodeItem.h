#pragma once

#include "mvvm/model/compounditem.h"
#include <string>

class NodeItem : public ModelView::CompoundItem
{
public:
    static inline const std::string P_NODE_NAME = "P_NODE_NAME";
    static inline const std::string P_NODE_ITEM = "P_NODE_ITEM";

	NodeItem();
};

class NodeListItem : public ModelView::CompoundItem {
public:
    static inline const std::string NODE_ITEMS = "NODE_ITEMS";
    
	NodeListItem();
};