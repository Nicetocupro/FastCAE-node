#include "fileModel.h"
#include <QDir>
#include <QFileInfo> // 确保包含了 QFileInfo
#include "mvvm/model/sessionitem.h"
#include <QDebug>

// FileNode 的构造函数
FileNode::FileNode(const QString& filePath)
	: ModelView::CompoundItem("FileType") // 固定模型类型名
	, m_filePath(filePath)
	, m_fileName(QFileInfo(filePath).fileName())
{
}

FileNode::FileNode()
	: ModelView::CompoundItem("FileType") // 默认构造函数也要指定同样的类型名
	, m_filePath("")
	, m_fileName("")
{
}

QString FileNode::filePath() const
{
	return m_filePath;
}

QString FileNode::fileName() const
{
	return m_fileName;
}

void FileNode::setFilePath(const QString& path)
{
	m_filePath = path;
	m_fileName = QFileInfo(path).fileName();
	setDisplayName(m_fileName.toStdString());
}


FileModel::FileModel()
	: ModelView::SessionModel()
{
	// 向模型注册 FileNode 项类型
	registerItem<FileNode>();
}

void FileModel::loadFromFolder(const QString& folderPath)
{
	qDebug() << "Registered model type for FileNode:"
			 << QString::fromStdString(FileNode().modelType());
	qDebug() << "Insert type requested:" << QString::fromStdString(Constants::FileType);

	clear();

	QDir		  dir(folderPath);
	QStringList	  filters = { "*" };
	QFileInfoList files	  = dir.entryInfoList(filters, QDir::Files);

	for(const QFileInfo& fileInfo : files) {
		ModelView::SessionItem* item = insertNewItem(Constants::FileType);
		if(auto fileNode = dynamic_cast<FileNode*>(item)) {
			fileNode->setFilePath(fileInfo.filePath());
		}
	}
}