#include "nodeListView.h"
#include "../utils/thumbDrag.h"

#include <qmimedata.h>
#include <qdatastream.h>
#include <qstandarditemmodel.h>
#include <qdrag.h>
#include <qevent.h>
#include <qapplication.h>

NodeListView::NodeListView(QWidget *parent)
	: QListView(parent)
{
	setDragEnabled(true);
	setDragDropMode(QAbstractItemView::DragOnly);
	setSelectionMode(QAbstractItemView::SingleSelection);
}

NodeListView::~NodeListView() = default;

void NodeListView::mousePressEvent(QMouseEvent* event) {
	if (event->button() == Qt::LeftButton) {
		startPos = event->pos();
	}
	QListView::mousePressEvent(event);
}

void NodeListView::mouseMoveEvent(QMouseEvent* event) {
	if (!(event->buttons() & Qt::LeftButton)) return;
	if ((event->pos() - startPos).manhattanLength() < QApplication::startDragDistance()) return;

	QModelIndex index = indexAt(startPos);
	if (!index.isValid()) return;

	QString data = model()->data(index).toString();
	QByteArray itemData;
	QDataStream dataStream(&itemData, QIODevice::WriteOnly);
	dataStream << data;
	QMimeData* mimeData = new QMimeData;
	mimeData->setData("application/x-testitem", itemData);

	ThumbDrag* dragImage = new ThumbDrag(this);
	dragImage->setupText(data);
	dragImage->setupIcon(QIcon(":/mvvmdemo/image/icon"));
	dragImage->setIconSize(18);  //default:20
	QPixmap pixmap = dragImage->grab();

	QDrag* drag = new QDrag(this);
	drag->setMimeData(mimeData);
	drag->setPixmap(pixmap);
	drag->setHotSpot(QPoint(pixmap.width() / 2, pixmap.height() / 2));
	drag->exec(Qt::CopyAction | Qt::MoveAction);
}

void NodeListView::dragEnterEvent(QDragEnterEvent* event) {
	if (event->source() == this) {
		event->setDropAction(Qt::MoveAction);
		event->accept();
	}
}

void NodeListView::dragMoveEvent(QDragMoveEvent* event) {
	if (event->source() == this) {
		event->setDropAction(Qt::MoveAction);
		event->accept();
	}
}
