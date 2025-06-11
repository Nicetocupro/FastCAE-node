#include "nodeListView.h"

#include "model/nodeList/nodeModel.h"
#include "viewmodel/nodeList/nodeListViewModel.h"

#include "mvvm/model/modelutils.h"
#include "mvvm/viewmodel/viewmodeldelegate.h"
#include "mvvm/viewmodel/viewmodelutils.h"

#include <QListView>
#include <QLayout>

namespace {
const QString NodeMimeType = "application/x-nodeitem";
}

NodeListView::NodeListView(QWidget* parent)
    : QWidget(parent)
    , m_listView(new QListView)
	, m_delegate(std::make_unique<ModelView::ViewModelDelegate>())
    , m_item(nullptr)
    , m_model(nullptr)
{
	auto layout = new QVBoxLayout;
	layout->addWidget(m_listView);
    setLayout(layout);

	connect(this, &NodeListView::addItem, this, &NodeListView::onAdd);
}

NodeListView::~NodeListView() = default;

void NodeListView::setModel(NodeModel* model, ModelView::SessionItem* root_item)
{
    if (!model)
        return;

    m_model = model;
    m_item = root_item;

    m_viewModel = std::make_unique<NodeListViewModel>(model);
    m_viewModel->setRootSessionItem(m_item);

    m_listView->setModel(m_viewModel.get());
    m_listView->setItemDelegate(m_delegate.get());
    m_listView->setSelectionMode(QAbstractItemView::SingleSelection);

    setAcceptDrops(true);
    m_listView->setDragEnabled(true);
}

void NodeListView::onAdd(std::string& name, std::string& item)
{
	m_model->appendItem(m_item, name, item);
}

std::vector<ModelView::SessionItem*> NodeListView::selected_items() const
{
	return ModelView::Utils::ParentItemsFromIndex(m_listView->selectionModel()->selectedIndexes());
}
