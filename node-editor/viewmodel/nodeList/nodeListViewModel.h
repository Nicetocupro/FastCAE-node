#pragma once

#include "mvvm/viewmodel/propertytableviewmodel.h"

namespace ModelView {
class SessionModel;
}

class NodeListViewModel : public ModelView::PropertyTableViewModel
{
    Q_OBJECT

public:
	NodeListViewModel(ModelView::SessionModel* model, QObject *parent = nullptr);

	Qt::ItemFlags flags(const QModelIndex& index) const override;
    QMimeData* mimeData(const QModelIndexList& index_list) const override;
    Qt::DropActions supportedDragActions() const override;
	bool dropMimeData(const QMimeData* data, Qt::DropAction action, int row, int column, const QModelIndex& parent) override;
};
