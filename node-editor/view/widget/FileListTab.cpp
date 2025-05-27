#include "FileListTab.h"
#include <QVBoxLayout>
#include <QDir>
#include <QFileDialog>
#include <QApplication>
#include <QMimeData>
#include <QDrag>

// FileListTab.cpp - 实现拖拽数据设置
FileListTab::FileListTab(QWidget* parent)
	: QWidget(parent)
	, fileListView(new QListWidget(this))
	, selectFolderBtn(new QPushButton("Select Folder", this))
{
	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(selectFolderBtn);
	layout->addWidget(fileListView);
	setLayout(layout);

	fileListView->setDragEnabled(true);
	fileListView->setSelectionMode(QAbstractItemView::SingleSelection);
	fileListView->setAcceptDrops(false); // 不接受外部拖入

	connect(selectFolderBtn, &QPushButton::clicked, this, &FileListTab::onFolderSelected);
	connect(fileListView, &QListWidget::itemDoubleClicked, this, &FileListTab::onFileDoubleClicked);
	connect(fileListView, &QListWidget::itemPressed, [this](QListWidgetItem* item) {
		if(item && QApplication::mouseButtons() & Qt::LeftButton) {
			onStartDrag(Qt::CopyAction);
		}
	});
}

void FileListTab::loadFilesFromFolder(const QString& folderPath)
{
	QDir		  dir(folderPath);
	QStringList	  filters = { "*.txt", "*.csv", "*.json", "*.xml" };
	QFileInfoList files	  = dir.entryInfoList(filters, QDir::Files);

	fileListView->clear();
	for(const QFileInfo& file : files) {
		QListWidgetItem* item = new QListWidgetItem(file.fileName(), fileListView);
		item->setData(Qt::UserRole, file.filePath()); // 存储完整路径
	}
}

void FileListTab::onStartDrag(Qt::DropAction action)
{
	QListWidgetItem* item = fileListView->currentItem();
	if(!item)
		return;

	QMimeData* mimeData = new QMimeData();
	QString	   filePath = item->data(Qt::UserRole).toString();
	mimeData->setUrls({ QUrl::fromLocalFile(filePath) }); // 使用标准格式
	mimeData->setText(filePath);						  // 兼容性处理

	QDrag* drag = new QDrag(this);
	drag->setMimeData(mimeData);
	drag->setPixmap(item->icon().pixmap(32, 32));
	drag->exec(action);
}

void FileListTab::onFileDoubleClicked(QListWidgetItem* item)
{
	Q_UNUSED(item);
	onFolderSelected(); // 双击刷新当前目录
}

void FileListTab::onFolderSelected()
{
	QString folder = QFileDialog::getExistingDirectory(this, "Select Folder");
	if(!folder.isEmpty()) {
		loadFilesFromFolder(folder);
	}
}