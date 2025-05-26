#include "StressHandleNode.h"

StressHandleNode::StressHandleNode()
    : BaseNodeDelegateModel(), InspectableFeature(this)
{
    _nodeCaption = QStringLiteral("Stress Data Handler");

    // This node takes VectorStringData as input
    _inputPorts = {
        {"1", VectorStringData::Type},
    };

    // This node outputs StressDataManagerData
    _outputPorts = {
        {"1", StressDataManagerData::Type},
    };

    initializeDataVectors();
}

void StressHandleNode::processInputs()
{
    // Get the input data for port 0 directly from _inputData
    std::shared_ptr<QtNodes::NodeData> inputNodeData = _inputData[0];

    // Attempt to cast to VectorStringData
    std::shared_ptr<VectorStringData> inputPathsData =
        std::dynamic_pointer_cast<VectorStringData>(inputNodeData);

    if (inputPathsData && !inputPathsData->value().empty()) {
        qDebug() << "StressHandleNode: Processing input with " << inputPathsData->value().size() << " paths.";

        // Extract the paths
        const std::vector<std::string>& paths = inputPathsData->value();

        IStressDataManager* manager = StressModule::getInstance();
        if (manager) {
            // Call the IImport method
            manager->IImport(paths);
            qDebug() << "StressHandleNode: Successfully called IImport on StressDataManager.";

            // Pass the manager directly if possible
            auto stressDataManagerOutput = std::make_shared<StressDataManagerData>(manager);

            // Set this StressDataManagerData as the output for port 0
            _outputData[0] = stressDataManagerOutput;
            Q_EMIT dataUpdated(0); // Notify the scene that output data has changed

			qInfo() << "StressHandleNode: outputData[0] is " << stressDataManagerOutput->toString();

        } else {
            qWarning() << "StressHandleNode: StressDataManager instance is null, cannot import.";
            _outputData[0] = nullptr; // Clear output if manager is not available
            Q_EMIT dataUpdated(0);
        }
    } else {
        qDebug() << "StressHandleNode: No valid VectorStringData input found or it's empty. Clearing output.";
        _outputData[0] = nullptr; // Clear output if no valid input
        Q_EMIT dataUpdated(0);
    }
}
