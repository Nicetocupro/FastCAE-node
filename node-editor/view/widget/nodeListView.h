#pragma once

#include <qlistview.h>

class NodeListView  : public QListView
{
	Q_OBJECT

public:
	explicit NodeListView(QWidget *parent = nullptr);
	~NodeListView();

	bool isDraging() const { return IsDraging; }
	int dragRow() const { return theDragRow; }

protected:
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void dragEnterEvent(QDragEnterEvent* event) override;
	void dragMoveEvent(QDragMoveEvent* event) override;

private:
	bool IsDraging = false;
	int theDragRow = -1;
	QPoint startPos;
};