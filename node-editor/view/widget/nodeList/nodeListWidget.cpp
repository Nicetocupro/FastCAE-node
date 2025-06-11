#include "nodeListWidget.h"

#include "nodeListView.h"
#include "model/nodeList/nodeModel.h"

#include <qlayout.h>

NodeListWidget::NodeListWidget(NodeModel* model, QWidget *parent)
	: QWidget(parent)
	, m_widget(new NodeListView)
{
	auto layout = new QVBoxLayout;
	layout->addWidget(m_widget);
	setLayout(layout);
	setModel(model);
}

void NodeListWidget::setModel(NodeModel* model)
{
	if (!model)
		return;
	m_model = model;
	auto containers = m_model->topItems();
	assert(containers.size() > 0);

	m_widget->setModel(m_model, containers[0]);
}

void NodeListWidget::addItem(QString& n, QString& i)
{
	std::string name = n.toStdString();
	std::string item = i.toStdString();
	Q_EMIT m_widget->addItem(name, item);
}
