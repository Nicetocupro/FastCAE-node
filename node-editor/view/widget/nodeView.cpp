#include "nodeView.h"
#include "nodeListView.h"
#include "model/nodeModel.h"

#include "mvvm/viewmodel/viewmodeldelegate.h"
#include "mvvm/viewmodel/defaultviewmodel.h"

#include <qboxlayout.h>
#include <qdebug.h>

View::View(Model *model, QWidget *parent)
	: QWidget(parent)
	, m_view(new NodeListView)
	, m_delegate(std::make_unique<ModelView::ViewModelDelegate>())
{
	setMouseTracking(true);
	auto layout = new QHBoxLayout;
	layout->setSpacing(6);
	layout->addWidget(m_view);
	setLayout(layout);
	setModel(model);
}

View::~View() = default;

void View::setModel(Model *model)
{
	if (!model)
		return;

	m_model = std::make_unique<ModelView::DefaultViewModel>(model);
	m_view->setModel(m_model.get());
	m_view->setItemDelegate(m_delegate.get());
}

