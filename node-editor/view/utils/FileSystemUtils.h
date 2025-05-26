#pragma once

#include <QString>
#include <QDir>
#include <vector>
#include <string>

namespace FileSystemUtils
{
	/**
	 * @brief Recursively finds all files with a given extension in a directory.
	 * @param directoryPath The path to the directory to search.
	 * @param extension The file extension to look for (e.g., ".lis").
	 * @param recursive If true, search subdirectories.
	 * @return A vector of absolute paths to the found files.
	 */
	std::vector<std::string> findFilesWithExtension(const QString& directoryPath, const QString& extension, bool recursive = false);
}
