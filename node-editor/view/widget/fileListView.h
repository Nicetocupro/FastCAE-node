#pragma once

#include <qlistview.h>
#include <qpoint.h>

class FileListView : public QListView {
	Q_OBJECT

public:
	explicit FileListView(QWidget* parent = nullptr);
	~FileListView();

protected:
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;

private:
	QPoint startPos;
};