#include "FileSystemUtils.h"
#include <QFileInfo>
#include <QDebug>

std::vector<std::string> FileSystemUtils::findFilesWithExtension(const QString& directoryPath, const QString& extension, bool recursive)
{
	std::vector<std::string> paths;
	QDir dir(directoryPath);

	if (!dir.exists())
	{
		qWarning() << "Directory does not exist:" << directoryPath;
		return paths;
	}

	// Filter for files and directories (if recursive)
	QDir::Filters filters = QDir::Files | QDir::NoDotAndDotDot;
	if (recursive) {
		filters |= QDir::Dirs;
	}

	for (const QFileInfo& entry : dir.entryInfoList(filters, QDir::SortFlag::Name | QDir::SortFlag::DirsFirst))
	{
		if (entry.isFile())
		{
			if (entry.suffix().compare(extension.mid(1), Qt::CaseInsensitive) == 0) // Compare suffix without the dot
			{
				paths.push_back(entry.absoluteFilePath().toStdString());
			}
		}
		else if (entry.isDir() && recursive)
		{
			// Recursively search subdirectories
			std::vector<std::string> subPaths = findFilesWithExtension(entry.absoluteFilePath(), extension, recursive);
			paths.insert(paths.end(), subPaths.begin(), subPaths.end());
		}
	}
	return paths;
}
