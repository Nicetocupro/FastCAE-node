#pragma once

#include "view/node/BaseNodeDelegateModel.h"
#include "view/feature/NodeDropTargetFeature.h"
#include "view/type/VectorStringData.hpp"
#include "view/type/StressDataManagerData.hpp"
#include "view/utils/FileSystemUtils.h"

#include "include/StressModule/WeldStressModule.h"
#include "include/StressModule/WeldStress/IStressDataManager.h"

#include <QFileInfo>

class StressInputNodeModel : public BaseNodeDelegateModel, public NodeDropTargetFeature
{
	NODE_MODEL_NAME("Stress Data Manager")
public:
    StressInputNodeModel():  BaseNodeDelegateModel(), NodeDropTargetFeature()
    {
        _nodeCaption = QStringLiteral("Stress Data Manager");

	    _inputPorts = {
		    {"1", VectorStringData::Type},
	    };

    	_outputPorts = {
    		{"1", StressDataManagerData::Type},
    	};

    	initializeDataVectors();

    	// getDropWidget()->setToolTip("Drop .lis files or a folder containing them, or VectorStringData.");
    }

	void processInputs() override {
    	// Get the input data for port 0 directly from _inputData
    	std::shared_ptr<QtNodes::NodeData> inputNodeData = _inputData[0];

    	// Attempt to cast to VectorStringData
    	std::shared_ptr<VectorStringData> inputPathsData =
			std::dynamic_pointer_cast<VectorStringData>(inputNodeData);

    	if (inputPathsData && !inputPathsData->value().empty()) {
    		qDebug() << "StressInputNodeModel: Processing input with " << inputPathsData->value().size() << " paths.";

    		// Extract the paths
    		const std::vector<std::string>& paths = inputPathsData->value();

    		IStressDataManager* manager = StressModule::getInstance();
    		if (manager) {
    			// Call the IImport method
    			manager->IImport(paths);
    			qDebug() << "StressInputNodeModel: Successfully called IImport on StressDataManager.";

    			// Pass the manager directly if possible
    			auto stressDataManagerOutput = std::make_shared<StressDataManagerData>(manager);

    			// Set this StressDataManagerData as the output for port 0
    			_outputData[0] = stressDataManagerOutput;

    		} else {
    			qWarning() << "StressInputNodeModel: StressDataManager instance is null, cannot import.";
    			_outputData[0] = nullptr; // Clear output if manager is not available
    		}
    	} else {
    		qDebug() << "StressInputNodeModel: No valid VectorStringData input found or it's empty.";
    		_outputData[0] = nullptr; // Clear output if no valid input
    	}
    }

	bool canAcceptDrag(const QMimeData* mimeData) const override
    {
        qDebug() << "StressInputNodeModel: canAcceptDrag called. Formats:" << mimeData->formats();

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

	bool handleDrop(const QMimeData* mimeData) override
    {
        qDebug() << "StressInputNodeModel: handleDrop called.";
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
            // Set the data to the first input port
            setInData(dataToSet, 0);
            // processInputs(); // Trigger node's processing logic
            return true;
        }

        qWarning() << "  Drop failed: No data could be processed.";
        return false;
    }

    // Override the embeddedWidget function to return the drop widget
    // This allows the node's UI to display the droppable area.
    QWidget* embeddedWidget() override { return getDropWidget(); }

// private:
// 	IStressDataManager* manager = nullptr;
};

REGISTER_NODE_MODEL(StressInputNodeModel, "example");