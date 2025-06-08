#pragma once

#include "mvvm/model/compounditem.h"
#include "mvvm/model/sessionmodel.h"
#include <string>

class DemoNode : public ModelView::CompoundItem {
public:
	DemoNode();
};

class Model : public ModelView::SessionModel {
public:
	Model();
};
