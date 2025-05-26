#pragma once

#include <QLabel>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDragLeaveEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QUrl>
#include <QFile>
#include <QTextStream>
#include <QTimer>
#include <QDebug>
#include <QString>

// Project-specific includes - Ensure these paths are correct
#include "view/registry/DataTypeRegistry.h"
#include "view/feature/NodeStateAccessorFeature.hpp"
#include "view/node/BaseNodeDelegateModel.h"
#include "view/type/CustomNodeData.h"

class FileDroppableLabel : public QLabel
{
    Q_OBJECT
public:
    FileDroppableLabel(PortType portType, PortIndex portIndex, BaseNodeDelegateModel* model, QWidget* parent = nullptr)
        : QLabel(parent), _portType(portType), _portIndex(portIndex), _model(model)
    {
        // Assert that the model is not null, vital for operation.
        Q_ASSERT(_model != nullptr && "FileDroppableLabel: Model cannot be null.");
        // Assert that this label is configured for an Input port, as it's a drop target.
        Q_ASSERT(_portType == PortType::In && "FileDroppableLabel: Must be configured for an Input port.");

        setAcceptDrops(true); // Crucial: Enable drop events for this widget.
        setFrameShape(QFrame::StyledPanel); // Set a visual frame for the label.
        setAlignment(Qt::AlignCenter); // Align text to the center.
        setMinimumHeight(30); // Set a minimum height for the label.
        // Allow text to wrap if it's long
        setWordWrap(true);


        _originalStyleSheet = styleSheet(); // Save the original stylesheet to restore it later.
        _targetDataType = _model->dataType(PortType::In, _portIndex); // Get the expected data type for this drop target.

        updateDisplayText(); // Initialize or update the text displayed on the label.
        // Set a tooltip to inform the user what type of data can be dropped here.
        setToolTip(QString("Drop a text file (.txt) here for Input Port '%1' (expects %2)")
                       .arg(_model->portCaption(PortType::In, _portIndex))
                       .arg(_targetDataType.name));
    }

    // Updates the text displayed on the label, usually showing current port info and value.
    void updateDisplayText() {
        if (!_model) return; // Guard against null model.

        NodeStateAccessorFeature accessor(_model); // Accessor to get model's internal data.
        const auto& inputDataVec = accessor.getInputData(); // Get the vector of input data.
        QString valueStr = "<No Data>"; // Default string if no data is present.

        // Check if the port index is valid and if data exists for this port.
        if (_portIndex < inputDataVec.size() && inputDataVec[_portIndex]) {
            // Try to cast the NodeData to CustomNodeData to access extended methods.
            std::shared_ptr<CustomNodeData> customData = std::dynamic_pointer_cast<CustomNodeData>(inputDataVec[_portIndex]);
            if (customData) {
                valueStr = customData->toString(); // Get string representation from CustomNodeData.
            } else {
                // Fallback if it's not CustomNodeData but still valid NodeData.
                valueStr = QString("[%1]").arg(inputDataVec[_portIndex]->type().name);
            }
        }
        // Set the label text, combining port caption, type name, and current value.
        setText(QString("In '%1' (%2):\n%3") // Added newline for better value display
                    .arg(_model->portCaption(PortType::In, _portIndex))
                    .arg(_targetDataType.name)
                    .arg(valueStr));
    }

protected:
    // Called when a drag operation enters the widget's boundaries.
    void dragEnterEvent(QDragEnterEvent* event) override
    {
        qDebug() << "[FileDroppableLabel Port:" << _portIndex << "] dragEnterEvent. MIME types:" << event->mimeData()->formats();
        // Check if the MIME data contains URLs (typical for file drags).
        if (event->mimeData()->hasUrls()) {
            QList<QUrl> urls = event->mimeData()->urls();
            if (urls.count() == 1 && urls.first().isLocalFile()) { // Accept only single local files
                QString filePath = urls.first().toLocalFile();
                // Basic check for .txt extension. More robust checks might involve MIME type sniffing if available.
                if (filePath.toLower().endsWith(".txt")) {
                    event->acceptProposedAction();
                    setStyleSheet("background-color: lightblue; border: 2px solid blue;"); // Feedback for potential file drop
                    qDebug() << "  Accepted .txt file drag:" << filePath;
                    return;
                } else {
                    qDebug() << "  Rejected: Not a .txt file:" << filePath;
                    setStyleSheet("background-color: lightyellow; border: 2px solid orange;"); // Feedback for non-txt file
                    event->ignore(); // Technically we could still accept and check content type in dropEvent
                }
            } else {
                 qDebug() << "  Rejected: Not a single local file.";
                 event->ignore();
            }
        } else {
            qDebug() << "  Rejected: Does not contain URLs.";
            event->ignore(); // If not file URLs, ignore.
        }
    }

    // Called when a drag operation is in progress over the widget.
    void dragMoveEvent(QDragMoveEvent* event) override
    {
        // Similar logic to dragEnterEvent to provide continuous visual feedback.
        // If dragEnterEvent accepted, this usually just needs to re-affirm.
        if (event->mimeData()->hasUrls()) {
            QList<QUrl> urls = event->mimeData()->urls();
            if (urls.count() == 1 && urls.first().isLocalFile() && urls.first().toLocalFile().toLower().endsWith(".txt")) {
                event->acceptProposedAction(); // Continue accepting.
                // Stylesheet is already set by dragEnterEvent, or could be re-applied if needed.
            } else {
                event->ignore();
            }
        } else {
            event->ignore();
        }
    }

    // Called when a drag operation leaves the widget's boundaries.
    void dragLeaveEvent(QDragLeaveEvent* event) override
    {
        qDebug() << "[FileDroppableLabel Port:" << _portIndex << "] dragLeaveEvent - Resetting style";
        setStyleSheet(_originalStyleSheet); // Restore the original stylesheet.
        event->accept(); // Accept the leave event itself.
    }

    // Called when the drop action is performed on the widget.
    void dropEvent(QDropEvent* event) override
    {
        qDebug() << "[FileDroppableLabel Port:" << _portIndex << "] dropEvent";
        setStyleSheet(_originalStyleSheet); // Reset stylesheet first.

        if (event->mimeData()->hasUrls()) {
            QList<QUrl> urls = event->mimeData()->urls();
            if (urls.count() == 1 && urls.first().isLocalFile()) {
                QString filePath = urls.first().toLocalFile();
                qDebug() << "  Attempting to drop file:" << filePath;

                if (!filePath.toLower().endsWith(".txt")) {
                    qWarning() << "  Drop rejected: File is not a .txt file -" << filePath;
                    event->ignore();
                    return;
                }

                QFile file(filePath);
                if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    qWarning() << "  Drop failed: Could not open file" << filePath << "Error:" << file.errorString();
                    event->ignore();
                    return;
                }

                QTextStream in(&file);
                QString fileContent = in.readAll();
                file.close();
                qDebug() << "  File content read (first 100 chars):" << fileContent.left(100);

                // Create a new data instance of the target port's type.
                std::shared_ptr<CustomNodeData> newDataInstance = std::dynamic_pointer_cast<CustomNodeData>(
                    DataTypeRegistry::instance().createDataInstance(_targetDataType.id)
                );

                if (newDataInstance && _model) { // Ensure instance creation and model are valid.
                    if (newDataInstance->fromString(fileContent)) {
                        qDebug() << "  Successfully parsed file content into data type:" << _targetDataType.name;
                        _model->setInData(newDataInstance, _portIndex); // Set the new data in the model.
                        updateDisplayText(); // Update the label to reflect the new data.

                        // Provide brief visual feedback for a successful drop.
                        setStyleSheet("background-color: darkseagreen; border: 2px solid green;");
                        QTimer::singleShot(1000, this, [this](){
                            setStyleSheet(_originalStyleSheet);
                        });
                        event->acceptProposedAction(); // Accept the drop action.
                        return; // Drop handled successfully.
                    } else {
                        qWarning() << "  Failed to parse file content (" << fileContent << ") into data type:" << _targetDataType.name;
                        // Optionally, provide user feedback about parsing failure.
                        setStyleSheet("background-color: salmon; border: 2px solid darkred;");
                         QTimer::singleShot(2000, this, [this](){ setStyleSheet(_originalStyleSheet); });
                    }
                } else {
                    qWarning() << "  Failed to create data instance for type" << _targetDataType.id << "or model is null.";
                }
            }
        }
        // If any check fails, ignore the drop action.
        event->ignore();
    }

private:
    PortType _portType;         // Stores the port type (In/Out). Expected to be 'In'.
    PortIndex _portIndex;       // Stores the index of the port this label represents.
    BaseNodeDelegateModel* _model; // Non-owning pointer to the associated model.
    QtNodes::NodeDataType _targetDataType; // The expected data type for this drop target.
    QString _originalStyleSheet; // Stores the initial stylesheet to restore it after visual feedback.
};
