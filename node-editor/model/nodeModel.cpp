#include "nodeModel.h"
#include "constant.h"

DemoNode::DemoNode()
	: ModelView::CompoundItem(::Constants::DemoType)
{
}

Model::Model()
	: ModelView::SessionModel()
{
	registerItem<DemoNode>();
}
