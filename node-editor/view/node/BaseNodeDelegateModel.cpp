#include "BaseNodeDelegateModel.h"

#include <QtCore/QJsonArray>
#include <QtCore/QJsonObject>
#include <QDebug>
#include <QMenu>

#include "view/command/NodeStateChangeCommand.h"
#include "view/type/CustomNodeData.h"

#include "view/widget/NodePropertyEditor/NodePropertyEditor.h"

BaseNodeDelegateModel::BaseNodeDelegateModel()
{
    // Constructor now does not do port-related initialization
    // _inputPorts, _outputPorts are populated by derived classes
    // _inputData, _outputData are initialized by initializeDataVectors
    connect(&_undoStack, &QUndoStack::canUndoChanged, this, [this](bool canUndo)
    {
        Q_EMIT undoRedoAvailabilityChanged(canUndo, _undoStack.canRedo());
    });
    connect(&_undoStack, &QUndoStack::canRedoChanged, this, [this](bool canRedo)
    {
        Q_EMIT undoRedoAvailabilityChanged(_undoStack.canUndo(), canRedo);
    });
}

void BaseNodeDelegateModel::setNodeCaption(const QString& caption)
{
    if (_nodeCaption != caption)
    {
        createUndoableStateChange([this, caption]()
        {
            _nodeCaption = caption;
            Q_EMIT nodeUpdated();
        }, QObject::tr("Change Caption to '%1'").arg(caption));
    }
}

QString BaseNodeDelegateModel::portCaption(PortType portType, PortIndex portIndex) const
{
    const auto& ports = (portType == PortType::In) ? _inputPorts : _outputPorts;
    if (static_cast<size_t>(portIndex) < ports.size())
    {
        return ports[portIndex].name;
    }
    return QString();
}

unsigned int BaseNodeDelegateModel::nPorts(PortType portType) const
{
    return static_cast<unsigned int>((portType == PortType::In) ? _inputPorts.size() : _outputPorts.size());
}

NodeDataType BaseNodeDelegateModel::dataType(PortType portType, PortIndex portIndex) const
{
    // Directly access protected members
    const auto& ports = (portType == PortType::In) ? _inputPorts : _outputPorts;
    if (static_cast<size_t>(portIndex) < ports.size())
    {
        return ports[portIndex].dataType;
    }
    return {"invalid", "Invalid"}; // Return invalid type
}

void BaseNodeDelegateModel::initializeDataVectors()
{
    _inputData.resize(_inputPorts.size());
    _outputData.resize(_outputPorts.size());
}

void BaseNodeDelegateModel::setInData(std::shared_ptr<NodeData> data, PortIndex portIndex)
{
    // Validate that the index is within the range of statically defined input ports
    if (static_cast<size_t>(portIndex) < _inputPorts.size())
    {
        // Check if data actually changed (this is a simple pointer check)
        if (_inputData[portIndex] != data)
        {
        	_inputData[portIndex] = data;
        	processInputs();
            // createUndoableStateChange([this, data, portIndex]()
            // {
            //     _inputData[portIndex] = data;
            //     processInputs();
            // }, QObject::tr("Set Input Data on Port %1").arg(portIndex));
        }
    }
    else
    {
        qWarning() << caption() << ": setInData - Index" << portIndex << "is out of input port range.";
    }
}

std::shared_ptr<NodeData> BaseNodeDelegateModel::outData(PortIndex portIndex)
{
    // Validate that the index is within the range of statically defined output ports
    if (static_cast<size_t>(portIndex) < _outputPorts.size())
    {
        // Check if internal data vector size is consistent (should ideally be guaranteed by initializeDataVectors)
        if (static_cast<size_t>(portIndex) < _outputData.size())
        {
            // Return cached data computed by processInputs()
            return _outputData[portIndex];
        }
        else
        {
            // This is an exceptional case, indicating a possible initialization or logic issue
            qWarning() << caption() << ": outData - Output cache size does not match port index" << portIndex << "!";
            return nullptr;
        }
    }
    else
    {
        qWarning() << caption() << ": outData requested an invalid output port index" << portIndex;
        return nullptr;
    }
}

void BaseNodeDelegateModel::inputConnectionCreated(const ConnectionId& connectionId)
{
    qDebug() << caption() << ": Input connection created - " << connectionId.outNodeId << ":" << connectionId.
        outPortIndex << "->" << connectionId.inPortIndex;
    PortIndex inPortIndex = connectionId.inPortIndex;

    if (static_cast<size_t>(inPortIndex) < _inputPorts.size())
    {
        _inputPorts[inPortIndex].connectionCount++;
        qDebug() << "  Input Port" << inPortIndex << "connection count:" << _inputPorts[inPortIndex].connectionCount;
    }
    else
    {
        qWarning() << "  Invalid input port index" << inPortIndex << "in inputConnectionCreated.";
    }
}

void BaseNodeDelegateModel::inputConnectionDeleted(const ConnectionId& connectionId)
{
    qDebug() << caption() << ": Input connection deleted - " << connectionId.outNodeId << ":" << connectionId.
        outPortIndex << "->" << connectionId.inPortIndex;
    PortIndex inPortIndex = connectionId.inPortIndex;

    // Check index validity
    if (static_cast<size_t>(inPortIndex) < _inputPorts.size())
    {
        if (_inputPorts[inPortIndex].connectionCount > 0)
        {
            _inputPorts[inPortIndex].connectionCount--; // Decrement count
        }
        else
        {
            // This shouldn't happen if signals are balanced, but good to note.
            qWarning() << "  Input Port" << inPortIndex << "connection count already zero before delete signal.";
        }
        qDebug() << "  Input Port" << inPortIndex << "connection count:" << _inputPorts[inPortIndex].connectionCount;

        // Invalidate data and recompute ONLY if it becomes completely disconnected (count is 0)
        if (_inputPorts[inPortIndex].connectionCount == 0)
        {
            if (static_cast<size_t>(inPortIndex) < _inputData.size() && _inputData[inPortIndex] != nullptr)
            {
                _inputData[inPortIndex].reset(); // Invalidate data
                processInputs(); // Recompute with missing data
                qDebug() << "  Input Port" << inPortIndex << "became disconnected. Data invalidated and recomputed.";
            }
        }
    }
    else
    {
        qWarning() << "  Invalid input port index" << inPortIndex << "in inputConnectionDeleted.";
    }
}

void BaseNodeDelegateModel::outputConnectionCreated(const ConnectionId& connectionId)
{
    qDebug() << caption() << ": Output connection created - " << connectionId.outPortIndex << "->" << connectionId.
        inNodeId << ":" << connectionId.inPortIndex;
    PortIndex outPortIndex = connectionId.outPortIndex;

    if (static_cast<size_t>(outPortIndex) < _outputPorts.size())
    {
        _outputPorts[outPortIndex].connectionCount++;
        qDebug() << "  Output Port" << outPortIndex << "connection count:" << _outputPorts[outPortIndex].
            connectionCount;
    }
    else
    {
        qWarning() << "  Invalid output port index" << outPortIndex << "in outputConnectionCreated.";
    }
}

void BaseNodeDelegateModel::outputConnectionDeleted(const ConnectionId& connectionId)
{
    qDebug() << caption() << ": Output connection deleted - " << connectionId.outPortIndex << "->" << connectionId.
        inNodeId << ":" << connectionId.inPortIndex;
    PortIndex outPortIndex = connectionId.outPortIndex;

    // Check index validity
    if (static_cast<size_t>(outPortIndex) < _outputPorts.size())
    {
        if (_outputPorts[outPortIndex].connectionCount > 0)
        {
            _outputPorts[outPortIndex].connectionCount--; // Decrement count
        }
        else
        {
            qWarning() << "  Output Port" << outPortIndex << "connection count already zero before delete signal.";
        }
        qDebug() << "  Output Port" << outPortIndex << "connection count:" << _outputPorts[outPortIndex].
            connectionCount;
    }
    else
    {
        qWarning() << "  Invalid output port index" << outPortIndex << "in outputConnectionDeleted.";
    }
}

QMenu* BaseNodeDelegateModel::getContextMenu(QWidget* parent)
{
	QMenu* contextMenu = new QMenu(parent);

	QAction *undoAction = contextMenu->addAction(QStringLiteral("Undo"));
	undoAction->setEnabled(_undoStack.canUndo());
	connect(undoAction, &QAction::triggered, this, &BaseNodeDelegateModel::undo);

	QAction *redoAction = contextMenu->addAction(QStringLiteral("Redo"));
	redoAction->setEnabled(_undoStack.canRedo());
	connect(redoAction, &QAction::triggered, this, &BaseNodeDelegateModel::redo);

	QAction *editAction = contextMenu->addAction(QStringLiteral("Edit"));
	connect(editAction, &QAction::triggered, [this]() {
		if (_propertyEditor) {
			_propertyEditor->setNodeModel(this);
			_propertyEditor->show();
		}
	});

	return contextMenu;
}

void BaseNodeDelegateModel::createUndoableStateChange(const QJsonObject& oldState, const QJsonObject& newState,
                                                      const QString& commandText)
{
    // Only push a command if the state actually changed.
    // A simple QJsonObject comparison might be expensive.
    // For now, we assume a change if the function was called.
    // A more robust check might involve comparing oldState and newState here if performance allows.
    if (oldState != newState)
    {
        // Basic check, might not be deep enough for all cases
        NodeStateChangeCommand* command = new NodeStateChangeCommand(this, oldState, newState);
        command->setText(commandText);
        _undoStack.push(command);
    }
    else
    {
        qDebug() << "createUndoableStateChange: State did not change, no command pushed.";
    }
}

void BaseNodeDelegateModel::createUndoableStateChange(std::function<void()> stateChangeFunction,
                                                      const QString& commandText)
{
    QJsonObject oldState = this->save();
    stateChangeFunction(); // Execute the function that actually changes the state
    QJsonObject newState = this->save();
    createUndoableStateChange(oldState, newState, commandText);
}

bool BaseNodeDelegateModel::undo()
{
    if (_undoStack.canUndo())
    {
        _undoStack.undo();
        return true;
    }
    return false;
}

bool BaseNodeDelegateModel::redo()
{
    if (_undoStack.canRedo())
    {
        _undoStack.redo();
        return true;
    }
    return false;
}

void BaseNodeDelegateModel::clearUndoStack()
{
    _undoStack.clear(); // This also updates canUndo/canRedo signals
}


// --- Helper function to save a single NodeData shared pointer ---
QJsonValue saveNodeData(std::shared_ptr<NodeData> dataPtr)
{
    if (!dataPtr)
    {
        return QJsonValue::Null; // Save null for empty data slots
    }

    QJsonObject dataObj;
    dataObj["typeId"] = dataPtr->type().id;

    // Attempt to cast to CustomNodeData and save its value
    CustomNodeData* customData = dynamic_cast<CustomNodeData*>(dataPtr.get());
    if (customData)
    {
        dataObj["value"] = customData->toJsonValue();
        dataObj["valueSaved"] = true; // Indicate that value was successfully saved
    }
    else
    {
        qWarning() << "saveNodeData: NodeData for type" << dataPtr->type().id <<
            "is not CustomNodeData, cannot save its value.";
        dataObj["valueSaved"] = false; // Indicate that value was NOT saved
        // Don't include a "value" key if not saved
    }
    return dataObj;
}

// --- Helper function to load a single NodeData shared pointer ---
std::shared_ptr<NodeData> loadNodeData(const QJsonValue& jsonVal)
{
    if (jsonVal.isNull())
    {
        return nullptr; // Load null for null entries
    }

    if (!jsonVal.isObject())
    {
        qWarning() << "loadNodeData: Invalid JSON value for NodeData.";
        return nullptr;
    }

    QJsonObject dataObj = jsonVal.toObject();
    if (!dataObj.contains("typeId") || !dataObj["typeId"].isString())
    {
        qWarning() << "loadNodeData: Missing or invalid 'typeId' in JSON object.";
        return nullptr;
    }
    QString typeId = dataObj["typeId"].toString();


    std::shared_ptr<NodeData> loadedData = DataTypeRegistry::instance().createDataInstance(typeId);

    if (!loadedData)
    {
        qWarning() << "loadNodeData: Failed to create data instance for type:" << typeId << ". Is it registered?";
        return nullptr; // Failed to create instance
    }

    // Check if value was intended to be saved and if it's a CustomNodeData
    // Check valueSaved flag first to know if we should expect a value
    if (dataObj.contains("valueSaved") && dataObj["valueSaved"].toBool())
    {
        CustomNodeData* customData = dynamic_cast<CustomNodeData*>(loadedData.get());
        if (customData)
        {
            if (dataObj.contains("value"))
            {
                if (!customData->fromJsonValue(dataObj["value"]))
                {
                    qWarning() << "loadNodeData: Failed to set value for type" << typeId << "from QVariant.";
                    // Instance was created, but value couldn't be set. Return the empty instance.
                }
            }
            else
            {
                qWarning() << "loadNodeData: 'valueSaved' is true but no 'value' key found for type" << typeId;
                // Instance was created, but value couldn't be loaded.
            }
        }
        else
        {
            qWarning() << "loadNodeData: 'valueSaved' is true but loaded data is not CustomNodeData for type" << typeId;
            // Instance was created, but it's not CustomNodeData, value couldn't be loaded.
        }
    }
    else
    {
        // 'valueSaved' was false or missing. The instance was created, but no value is expected to be loaded into it.
        // This is valid if the data type doesn't support CustomNodeData or wasn't intended to save state this way.
    }

    return loadedData;
}


QJsonObject BaseNodeDelegateModel::save() const
{
	QJsonObject modelJson = NodeDelegateModel::save();
	modelJson["caption"] = _nodeCaption; // Save the current caption

	// Save input data (Save data content)
	if (shouldSavePortData(PortType::In, -1)) {
		QJsonArray inputDataArray;
		for (PortIndex i = 0; i < _inputPorts.size(); ++i)
		{
			inputDataArray.append(
				shouldSavePortData(PortType::In, i) ?
				saveNodeData(_inputData[i]) : QJsonValue::Null);
		}
		modelJson["inputData"] = inputDataArray;
		modelJson["inputDataSaved"] = true;
	}
	else
	{
		modelJson["inputDataSaved"] = false;
	}

	// Save output data
	if (shouldSavePortData(PortType::In, -1)) {
		QJsonArray outputDataArray;
		for (PortIndex i = 0; i < _outputPorts.size(); ++i)
		{
			outputDataArray.append(
				shouldSavePortData(PortType::Out, i) ?
				saveNodeData(_outputData[i]) : QJsonValue::Null);
		}
		modelJson["outputData"] = outputDataArray;
		modelJson["outputDataSaved"] = true;
	}
	else
	{
		modelJson["outputDataSaved"] = false;
	}

	qDebug() << "BaseNodeDelegateModel::save" << modelJson;
	return modelJson;
}

void BaseNodeDelegateModel::load(QJsonObject const& p)
{
    NodeDelegateModel::load(p);

    // Load the caption
    if (p.contains("caption") && p["caption"].isString())
    {
        _nodeCaption = p["caption"].toString();
    }
    else
    {
        // Fallback: if no caption found, use default caption
        _nodeCaption = "New Node";
    }

    // IMPORTANT: Assumes _inputData and _outputData vectors have ALREADY been sized
    // correctly based on the node type's static port definitions (in the constructor)
    // OR correctly sized by a derived class (like DynamicPortsNodeModel) AFTER loading
    // the dynamic port definitions.

    // Load input data values
    // Only attempt to load inputData if 'inputDataSaved' flag is true and the array exists
    if (p.contains("inputDataSaved") && p["inputDataSaved"].toBool() && p.contains("inputData") && p["inputData"].isArray())
    {
        QJsonArray inputDataArray = p["inputData"].toArray();
        int dataToLoadCount = std::min(inputDataArray.size(), (int)_inputData.size());

        for (int i = 0; i < dataToLoadCount; ++i)
        {
            // Only load if the JSON value is not Null.
            // If it's Null, _inputData[i] remains as initialized (e.g., default values or nullptr).
            if (!inputDataArray[i].isNull())
            {
                _inputData[i] = loadNodeData(inputDataArray[i]);
            }
        }
        qDebug() << "BaseNodeDelegateModel::load: Input data processed.";
    }
    else
    {
        qDebug() << "BaseNodeDelegateModel::load: 'inputDataSaved' is false or 'inputData' array not found/invalid in JSON. Inputs will remain as initialized.";
    }

    // Load output data values
    // Only attempt to load outputData if 'outputDataSaved' flag is true and the array exists
    if (p.contains("outputDataSaved") && p["outputDataSaved"].toBool() && p.contains("outputData") && p["outputData"].isArray())
    {
        QJsonArray outputDataArray = p["outputData"].toArray();
        int dataToLoadCount = std::min(outputDataArray.size(), (int)_outputData.size());

        for (int i = 0; i < dataToLoadCount; ++i)
        {
            // Only load if the JSON value is not Null.
            // If it's Null, _outputData[i] remains as initialized (e.g., default values or nullptr).
            if (!outputDataArray[i].isNull())
            {
                _outputData[i] = loadNodeData(outputDataArray[i]);
            }
        }
        qDebug() << "BaseNodeDelegateModel::load: Output data processed.";
    }
    else
    {
        qDebug() << "BaseNodeDelegateModel::load: 'outputDataSaved' is false or 'outputData' array not found/invalid in JSON. Outputs will remain as initialized.";
    }

    // processInputs() is never automatically called by load().
    // It is now the responsibility of the system or a derived class to explicitly call
    // processInputs() after loading if recalculation is needed.
}


void BaseNodeDelegateModel::onNodeContextMenu(QPointF const pos)
{
	Q_UNUSED(pos);
	QWidget* parentWidget = qobject_cast<QWidget*>(sender());
	QMenu* menu = getContextMenu(parentWidget);
	menu->exec(QCursor::pos());
	menu->deleteLater();
}