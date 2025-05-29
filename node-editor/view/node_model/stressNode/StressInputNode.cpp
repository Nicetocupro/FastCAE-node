#include "StressInputNode.h"

StressInputNode::StressInputNode()
    : BaseNodeDelegateModel(), NodeDropTargetFeature()
{
    _nodeCaption = QStringLiteral("Stress Data Input");

    // This node outputs file paths as VectorStringData
    _outputPorts = {
        {"1", VectorStringData::Type},
    };

    initializeDataVectors();

    // getDropWidget()->setToolTip("Drop .lis files or a folder containing them.");
}

void StressInputNode::processInputs()
{
    // This node does not process inputs. Its primary function is to provide output based on user interaction (drop).
    // The output is set directly in handleDrop.
    qDebug() << "StressInputNode: processInputs called (empty implementation).";
}

bool StressInputNode::canAcceptDrag(const QMimeData* mimeData) const
{
    qDebug() << "StressInputNode: canAcceptDrag called. Formats:" << mimeData->formats();

    // 1. Allow CustomNodeData of type VectorStringData
    if (CustomNodeData::containsExceptedNodeDataType(mimeData, VectorStringData::Type.id))
    {
        qDebug() << "  Accepting: CustomNodeData of type VectorStringData.";
        return true;
    }

    // 2. Allow multiple files, but all must be *.lis
    if (mimeData->hasUrls())
    {
        QList<QUrl> urls = mimeData->urls();
        if (!urls.isEmpty())
        {
            // Check if all URLs are local files and end with .lis
            bool allLisFiles = std::all_of(urls.begin(), urls.end(), [](const QUrl& url) {
                return url.isLocalFile() && QFileInfo(url.toLocalFile()).suffix().compare("lis", Qt::CaseInsensitive) == 0;
            });

            if (allLisFiles)
            {
                qDebug() << "  Accepting: All URLs are .lis files.";
                return true;
            }
            else
            {
                qDebug() << "  Rejecting: Not all URLs are .lis files or not local files.";
            }
        }
    }

    // 3. Allow a single folder
    if (mimeData->hasUrls())
    {
        QList<QUrl> urls = mimeData->urls();
        if (urls.count() == 1 && urls.first().isLocalFile())
        {
            QFileInfo fileInfo(urls.first().toLocalFile());
            if (fileInfo.isDir())
            {
                qDebug() << "  Accepting: Single directory.";
                return true;
            }
            else
            {
                qDebug() << "  Rejecting: Not a single directory.";
            }
        }
    }

    qDebug() << "  Rejecting: No suitable format found.";
    return false;
}

bool StressInputNode::handleDrop(const QMimeData* mimeData)
{
    qDebug() << "StressInputNode: handleDrop called.";
    std::shared_ptr<VectorStringData> dataToSet = nullptr;
    std::vector<std::string> paths;

    // Try to handle CustomNodeData first
    if (CustomNodeData::containsExceptedNodeDataType(mimeData, VectorStringData::Type.id))
    {
        dataToSet = std::dynamic_pointer_cast<VectorStringData>(
            CustomNodeData::createFromMimeDataIfTypeMatches(mimeData, VectorStringData::Type.id)
        );
        if (dataToSet) {
            qDebug() << "  Successfully handled CustomNodeData drop.";
        } else {
            qWarning() << "  Failed to parse CustomNodeData despite type match.";
        }
    }
    // If not CustomNodeData, try handling URLs
    else if (mimeData->hasUrls())
    {
        QList<QUrl> urls = mimeData->urls();
        if (!urls.isEmpty())
        {
            // Check if it's a single directory first
            if (urls.count() == 1 && urls.first().isLocalFile())
            {
                QFileInfo fileInfo(urls.first().toLocalFile());
                if (fileInfo.isDir())
                {
                    qDebug() << "  Handling dropped directory:" << fileInfo.absoluteFilePath();
                    // Find all .lis files recursively in the dropped directory
                    paths = FileSystemUtils::findFilesWithExtension(fileInfo.absoluteFilePath(), ".lis", true);
                }
            }

            // If not a single directory, or if it was a directory and no .lis files were found there yet,
            // check for multiple .lis files directly
            if (paths.empty())
            {
                bool allLisFiles = true;
                for (const QUrl& url : urls)
                {
                    if (url.isLocalFile() && QFileInfo(url.toLocalFile()).suffix().compare("lis", Qt::CaseInsensitive) == 0)
                    {
                        paths.push_back(url.toLocalFile().toStdString());
                    }
                    else
                    {
                        allLisFiles = false; // Found a non-.lis file or non-local file
                        paths.clear(); // Clear any partially collected paths
                        break;
                    }
                }

                if (!allLisFiles) {
                     qWarning() << "  Drop contains non-.lis files or non-local files, or is not a valid single directory.";
                     return false; // Indicate failure
                }
            }

            if (!paths.empty())
            {
                dataToSet = std::make_shared<VectorStringData>(paths);
                qDebug() << "  Successfully handled file/directory drop. Found" << paths.size() << "paths.";
            }
            else
            {
                qWarning() << "  No valid .lis files found in drop.";
                return false;
            }
        }
    }

    if (dataToSet)
    {
        // Set the data to the first output port
        _outputData[0] = dataToSet;
        Q_EMIT dataUpdated(0); // Notify the scene that output data has changed
        return true;
    }

    qWarning() << "  Drop failed: No data could be processed.";
    return false;
}

QWidget* StressInputNode::embeddedWidget()
{
    return getDropWidget();
}
