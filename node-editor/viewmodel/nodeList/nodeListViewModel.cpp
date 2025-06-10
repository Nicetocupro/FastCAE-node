#include "dragviewmodel.h"

#include "mvvm/model/sessionitem.h"
#include "mvvm/model/sessionmodel.h"
#include "mvvm/viewmodel/viewmodelutils.h"
#include "mvvm/widgets/widgetutils.h"

#include <QByteArray>
#include <QDataStream>
#include <QMimeData>
#include <algorithm>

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
    auto items = Utils::ParentItemsFromIndex(index_list);

    QStringList identifiers;
    for (auto item : Utils::ParentItemsFromIndex(index_list))
        identifiers.append(QString::fromStdString(item->identifier()));

    mime_data->setData(NodeMimeType, Utils::serialize(identifiers));
    return mime_data;
}

Qt::DropActions NodeListViewModel::supportedDragActions() const
{
    return Qt::TargetMoveAction;
}