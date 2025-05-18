#pragma once

#include <QObject>

class UseNodeList : public QObject
{
	Q_OBJECT

public:
	UseNodeList(QObject* parent);
	~UseNodeList();

public Q_SLOTS:
	void add_node();
	void remove_node();
	void update_node();
};
