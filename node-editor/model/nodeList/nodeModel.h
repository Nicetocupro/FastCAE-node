#pragma once

#include "mvvm/model/sessionmodel.h"

namespace ModelView {
class SessionItem;
}

class NodeModel : public ModelView::SessionModel
{
public:
	NodeModel();

	void appendItem(ModelView::SessionItem* item, std::string& name, std::string& itenName);

private:
	void populateModel();
};
