#include "nodeListViewModel.h"

#include "mvvm/model/sessionitem.h"
#include "mvvm/model/sessionmodel.h"
#include "mvvm/viewmodel/viewmodelutils.h"
#include "mvvm/widgets/widgetutils.h"

#include <QByteArray>
#include <QDataStream>
#include <QMimeData>

namespace {
const QString NodeMimeType = "application/x-nodeitem";
}

NodeListViewModel::NodeListViewModel(ModelView::SessionModel* model, QObject* parent)
    : PropertyTableViewModel(model, parent)
{}

Qt::ItemFlags NodeListViewModel::flags(const QModelIndex& index) const
{
    Qt::ItemFlags default_flags = PropertyTableViewModel::flags(index);
    if (index.isValid())
        return Qt::ItemIsDragEnabled | default_flags;
    return default_flags;
}

QMimeData* NodeListViewModel::mimeData(const QModelIndexList& index_list) const
{
	auto mime_data = new QMimeData;

 //    QStringList identifiers;
	// for (auto item : ModelView::Utils::ParentItemsFromIndex(index_list))
 //        identifiers.append(QString::fromStdString(item->identifier()));

	// mime_data->setData(NodeMimeType, ModelView::Utils::serialize(identifiers));
	QByteArray d;
	QDataStream stream(&d, QIODevice::WriteOnly);
	stream << data(index_list[0]).toString();
	mime_data->setData(NodeMimeType, d);
    return mime_data;
}

Qt::DropActions NodeListViewModel::supportedDragActions() const
{
	return Qt::MoveAction;
}

bool NodeListViewModel::dropMimeData(const QMimeData* data, Qt::DropAction action, int row, int column, const QModelIndex& parent)
{
	if (!data->hasFormat(NodeMimeType))
		return false;

	int requested_row = parent.isValid() ? parent.row() : row;

	// retrieving list of item identifiers and accessing items
	auto identifiers = ModelView::Utils::deserialize(data->data(NodeMimeType));
	for (const auto& id : identifiers) {
		auto item = sessionModel()->findItem(id.toStdString());

		int row = std::clamp(requested_row, 0, item->parent()->itemCount(item->tagRow().tag) - 1);
		sessionModel()->moveItem(item, rootSessionItem(), {"", row});
	}

	return false;
}
