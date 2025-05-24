#pragma once

#include <QTreeWidget>
#include <qjsonobject.h>
#include <qjsonarray.h>

class NodeInfo : public QTreeWidget
{
	Q_OBJECT

public:
	NodeInfo(QWidget* parent = nullptr);
	~NodeInfo();

signals:
	void nodeUpdate(QString node_name, QJsonArray input, QJsonArray output);

protected:
	void contextMenuEvent(QContextMenuEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;

private:
	void setItem();
	void onNodeUpdate(QString node_name, QJsonArray input, QJsonArray output);
};
