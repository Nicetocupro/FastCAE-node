#pragma once

#include <QWidget>

class NodeModel;
class NodeListView;

class NodeListWidget  : public QWidget
{
	Q_OBJECT

public:
	explicit NodeListWidget(NodeModel *model = nullptr, QWidget *parent = nullptr);

	void setModel(NodeModel* model);

	void addItem(QString& t, QString& n);

private:
	NodeListView* m_widget{ nullptr };
	NodeModel* m_model{ nullptr };
};
