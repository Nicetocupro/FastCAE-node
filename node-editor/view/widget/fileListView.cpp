// fileListView.cpp
#include "fileListView.h"
#include <qevent.h>
#include <qmimedata.h>
#include <qdrag.h>
#include <qapplication.h>
#include <qurl.h>
#include <QDebug>

#include "model/fileModel.h"
#include "mvvm/viewmodel/viewmodel.h"
#include "mvvm/viewmodel/viewitem.h"
#include "mvvm/model/sessionitem.h"

FileListView::FileListView(QWidget* parent)
	: QListView(parent)
{
	setDragEnabled(true);
	setDragDropMode(QAbstractItemView::DragOnly);
	setSelectionMode(QAbstractItemView::ExtendedSelection); // 修改为 ExtendedSelection 以支持多选
	setAcceptDrops(false);
	qDebug() << "FileListView created. Drag enabled. Selection mode: ExtendedSelection.";
}

FileListView::~FileListView() = default;

void FileListView::mousePressEvent(QMouseEvent* event)
{
	if(event->button() == Qt::LeftButton) {
		startPos = event->pos();
		qDebug() << "FileListView: Mouse pressed at" << startPos;
	}
	QListView::mousePressEvent(event);
}

void FileListView::mouseMoveEvent(QMouseEvent* event)
{
	if(!(event->buttons() & Qt::LeftButton))
		return;
	if((event->pos() - startPos).manhattanLength() < QApplication::startDragDistance())
		return;

	// 获取所有选中的索引
	QModelIndexList indexes = selectedIndexes();
	if(indexes.isEmpty()) {
		qDebug() << "FileListView: Drag started, but no items selected.";
		return;
	}

	QStringList filePaths;
	QList<QUrl> urls;

	auto		viewModel = static_cast<const ModelView::ViewModel*>(model());

	for(const QModelIndex& index : indexes) {
		if(!index.isValid()) {
			qDebug() << "FileListView: Drag started, but an invalid index was found.";
			continue;
		}

		auto viewItem = viewModel->viewItemFromIndex(index);
		if(!viewItem) {
			qDebug() << "FileListView: Drag started, but viewItem is null for an index.";
			continue;
		}

		ModelView::SessionItem* sessionItem = viewItem->item();
		if(!sessionItem) {
			qDebug() << "FileListView: Drag started, but sessionItem is null from viewItem for an "
						"index.";
			continue;
		}

		const FileNode* fileNode = dynamic_cast<const FileNode*>(sessionItem);
		if(!fileNode) {
			qDebug() << "FileListView: Drag started, but sessionItem is not a FileNode for an "
						"index. Actual model type:"
					 << QString::fromStdString(sessionItem->modelType());
			continue;
		}

		QString filePath = fileNode->filePath();
		filePaths.append(filePath);
		urls.append(QUrl::fromLocalFile(filePath));
		qDebug() << "FileListView: Adding file to drag:" << filePath;
	}

	if(filePaths.isEmpty()) {
		qDebug() << "FileListView: No valid file paths to drag.";
		return;
	}

	QMimeData* mimeData = new QMimeData();
	mimeData->setUrls(urls);				 // 设置所有文件的 URL
	mimeData->setText(filePaths.join("\n")); // 将所有文件路径用换行符连接起来

	qDebug() << "FileListView: Starting drag for multiple files. Total files:" << filePaths.size();
	for(const QUrl& url : mimeData->urls()) {
		qDebug() << "FileListView: MIME Data contains URL:" << url.toLocalFile();
	}
	qDebug() << "FileListView: MIME Data contains Text (joined paths):\n" << mimeData->text();

	for(const QString& format : mimeData->formats()) {
		qDebug() << "FileListView: MIME Data format:" << format;
	}

	QDrag* drag = new QDrag(this);
	drag->setMimeData(mimeData);
	drag->exec(Qt::CopyAction);
	qDebug() << "FileListView: Drag operation executed for multiple files.";
}