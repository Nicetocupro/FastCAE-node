#include "allnodelist.h"
#include <QMimeData>
#include <QDataStream>

AllNodeList::AllNodeList(QWidget* parent)
	: QListWidget(parent)
{
	setDragEnabled(true);
	setDragDropMode(QAbstractItemView::DragOnly);
	setSelectionMode(QAbstractItemView::SingleSelection);

	viewport()->installEventFilter(this);

	connect(this, &AllNodeList::add_item, this, &AllNodeList::addListItem);
}

AllNodeList::~AllNodeList()
{}

QMimeData* AllNodeList::mimeData(const QList<QListWidgetItem*> items) const
{
	QMimeData* mimeData = QListWidget::mimeData(items);
	if (items.isEmpty()) return mimeData;

	QByteArray data;
	QDataStream stream(&data, QIODevice::WriteOnly);

	// 序列化关键数据
	const QListWidgetItem* item = items.first();
	stream << items.first()->data(Qt::UserRole).toString();

	mimeData->setData("application/x-nodeitem", data);
	return mimeData;
}

void AllNodeList::addListItem(const QString& text, const QString& modelName)
{
	QListWidgetItem* item = new QListWidgetItem(text);
	item->setData(Qt::UserRole, modelName);
	addItem(item);
}
