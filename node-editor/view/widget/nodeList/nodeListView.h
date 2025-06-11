#pragma once

#include <qwidget.h>

#include "mvvm/viewmodel/propertytableviewmodel.h"

class NodeModel;

class QListView;
class QBoxLayout;
class QItemSelectionModel;

namespace ModelView {
class ViewModel;
class ViewModelDelegate;
class SessionItem;
}

class NodeListView : public QWidget
{
    Q_OBJECT

public:
	NodeListView(QWidget* parent = nullptr);
	~NodeListView();

	void setModel(NodeModel* model, ModelView::SessionItem* root_item = nullptr);

signals:
	void addItem(std::string& name, std::string& item);

private slots:
	void onAdd(std::string& name, std::string& item);

private:
    std::vector<ModelView::SessionItem*> selected_items() const;

    QListView* m_listView{nullptr};
    std::unique_ptr<ModelView::ViewModel> m_viewModel;
    std::unique_ptr<ModelView::ViewModelDelegate> m_delegate;
    ModelView::SessionItem* m_item{nullptr};
    NodeModel* m_model{nullptr};
};
