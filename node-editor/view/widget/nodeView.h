#pragma once

#include <QWidget>

namespace ModelView {
	class ViewModel;
	class ViewModelDelegate;
}

class Model;
class NodeListView;

class View  : public QWidget
{
	Q_OBJECT

public:
	View(Model *model = nullptr, QWidget *parent = nullptr);
	virtual ~View() override;

	void setModel(Model* model);

private:
	NodeListView* m_view{ nullptr };

    std::unique_ptr<ModelView::ViewModel> m_model;
    std::unique_ptr<ModelView::ViewModelDelegate> m_delegate;
};

