#include "StressHandleNodeWithImage.h"
#include <QDebug> // For qDebug, qWarning, qInfo

StressHandleNodeWithImage::StressHandleNodeWithImage()
    : BaseNodeDelegateModel(),
      InspectableFeature(this), // Initialize InspectableFeature
      ImageDisplayFeature()     // Initialize ImageDisplayFeature
{
    _nodeCaption = QStringLiteral("Stress Data Handler"); // Caption shown in context menu

    // This node takes VectorStringData as input
    _inputPorts = {
        {"1", VectorStringData::Type},
    };

    // This node outputs StressDataManagerData
    _outputPorts = {
        {"1", StressDataManagerData::Type},
    };

    initializeDataVectors(); // Initializes _inputData and _outputData vectors

    // Crucially, initialize features AFTER the object is fully constructed
    // to ensure _imageLabel and other members are ready.
    initializeFeatures();
}

void StressHandleNodeWithImage::initializeFeatures()
{
    // Calls are safe here because the object is fully constructed
    setImageVisible(true);
    // Set a placeholder image path. Make sure this path exists in your Qt Resource File (.qrc)
    setImagePath(":/MyNode/test1.png"); // Example placeholder image

    // Install event filter on the image label to handle resize events
    if (_imageLabel) {
        _imageLabel->installEventFilter(this);
    }
}

void StressHandleNodeWithImage::processInputs()
{
    // Get the input data for port 0 directly from _inputData
    std::shared_ptr<QtNodes::NodeData> inputNodeData = _inputData[0];

    // Attempt to cast to VectorStringData
    std::shared_ptr<VectorStringData> inputPathsData =
        std::dynamic_pointer_cast<VectorStringData>(inputNodeData);

    if (inputPathsData && !inputPathsData->value().empty()) {
        qDebug() << "StressHandleNodeWithImage: Processing input with " << inputPathsData->value().size() << " paths.";

        // Extract the paths
        const std::vector<std::string>& paths = inputPathsData->value();

        IStressDataManager* manager = StressModule::getInstance();
        if (manager) {
            // Call the IImport method
            manager->IImport(paths);
            qDebug() << "StressHandleNodeWithImage: Successfully called IImport on StressDataManager.";

            // Pass the manager directly if possible
            auto stressDataManagerOutput = std::make_shared<StressDataManagerData>(manager);

            // Set this StressDataManagerData as the output for port 0
            _outputData[0] = stressDataManagerOutput;
            Q_EMIT dataUpdated(0); // Notify the scene that output data has changed

            qInfo() << "StressHandleNodeWithImage: outputData[0] is " << stressDataManagerOutput->toString();

        } else {
            qWarning() << "StressHandleNodeWithImage: StressDataManager instance is null, cannot import.";
            _outputData[0] = nullptr; // Clear output if manager is not available
            Q_EMIT dataUpdated(0);
        }
    } else {
        qDebug() << "StressHandleNodeWithImage: No valid VectorStringData input found or it's empty. Clearing output.";
        _outputData[0] = nullptr; // Clear output if no valid input
        Q_EMIT dataUpdated(0);
    }
}

QWidget* StressHandleNodeWithImage::embeddedWidget()
{
    // Get the QLabel managed by ImageDisplayFeature.
    QLabel* label = getImageWidget();

    // Return the label if it exists and the image should be visible.
    if (label && isImageVisible()) {
        return label;
    }

    // Otherwise, return the base class's widget (usually nullptr).
    // In this case, since captionVisible() is false, there's no default BaseNodeDelegateModel widget.
    return BaseNodeDelegateModel::embeddedWidget();
}

bool StressHandleNodeWithImage::eventFilter(QObject* object, QEvent* event)
{
    // First, let ImageDisplayFeature handle the event (especially for _imageLabel's Resize events)
    if (handleImageEventFilter(object, event)) {
        return true; // Event was handled by Image Feature
    }

    // If Image Feature didn't handle it, pass to the base class's event filter
    return BaseNodeDelegateModel::eventFilter(object, event);
}
