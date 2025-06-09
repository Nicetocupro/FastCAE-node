#pragma once

#include "mvvm/model/compounditem.h"
#include "mvvm/model/sessionmodel.h"
#include <QString>
#include <QFileInfo>

namespace Constants {
	inline const std::string FileType = "FileType";
}

class FileNode : public ModelView::CompoundItem {
public:
	FileNode(const QString& filePath);
	FileNode();

	QString		filePath() const;
	QString		fileName() const;
	void		setFilePath(const QString&);

private:
	QString m_filePath;
	QString m_fileName;
};

class FileModel : public ModelView::SessionModel {
public:
	FileModel();
	void loadFromFolder(const QString& folderPath);
};