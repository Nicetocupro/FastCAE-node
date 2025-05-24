#include "BaseNodeDelegateModel.h"

#include <QtCore/QJsonArray>
#include <QtCore/QJsonObject>
#include <QDebug>
#include <QMenu>

#include "view/command/NodeStateChangeCommand.h"
#include "view/type/CustomNodeData.h"

BaseNodeDelegateModel::BaseNodeDelegateModel()
{
    // 构造函数现在不做端口相关的初始化
    // _inputPorts, _outputPorts 由派生类填充
    // _inputData, _outputData 由 initializeDataVectors 初始化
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

// --- 端口信息 ---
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
    // 直接访问 protected 成员
    const auto& ports = (portType == PortType::In) ? _inputPorts : _outputPorts;
    if (static_cast<size_t>(portIndex) < ports.size())
    {
        return ports[portIndex].dataType;
    }
    return {"invalid", "Invalid"}; // 返回无效类型
}

// --- 内部辅助函数 ---
void BaseNodeDelegateModel::initializeDataVectors()
{
    _inputData.resize(_inputPorts.size());
    _outputData.resize(_outputPorts.size());
}

// --- 数据处理 ---
void BaseNodeDelegateModel::setInData(std::shared_ptr<NodeData> data, PortIndex portIndex)
{
    // 验证索引是否在静态定义的输入端口范围内
    if (static_cast<size_t>(portIndex) < _inputPorts.size())
    {
        // 检查数据是否实际更改（这里是简单的指针检查）
        if (_inputData[portIndex] != data)
        {
            createUndoableStateChange([this, data, portIndex]()
            {
                _inputData[portIndex] = data;
                processInputs();
            }, QObject::tr("Set Input Data on Port %1").arg(portIndex));
        }
    }
    else
    {
        qWarning() << caption() << ": setInData - 索引" << portIndex << "超出了输入端口范围。";
    }
}

std::shared_ptr<NodeData> BaseNodeDelegateModel::outData(PortIndex portIndex)
{
    // 验证索引是否在静态定义的输出端口范围内
    if (static_cast<size_t>(portIndex) < _outputPorts.size())
    {
        // 检查内部数据向量大小是否一致（理论上应该由 initializeDataVectors 保证）
        if (static_cast<size_t>(portIndex) < _outputData.size())
        {
            // 返回由 processInputs() 计算的缓存数据
            return _outputData[portIndex];
        }
        else
        {
            // 这是一个异常情况，说明初始化或逻辑可能有问题
            qWarning() << caption() << ": outData - 输出缓存大小与端口索引" << portIndex << "不匹配！";
            // 尝试修正，但这可能掩盖了根本问题
            // _outputData.resize(_outputPorts.size());
            return nullptr;
        }
    }
    else
    {
        qWarning() << caption() << ": outData 请求了无效的输出端口索引" << portIndex;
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

    // Saving input ports info (definitions) and output ports info (definitions)
    // is NOT done in the base class. This is the responsibility of derived classes
    // like DynamicPortsNodeModel if their ports are dynamic.

    // Save input data (Save data content)
    QJsonArray inputDataArray;
    for (const auto& dataPtr : _inputData)
    {
        inputDataArray.append(saveNodeData(dataPtr));
    }
    modelJson["inputData"] = inputDataArray;

    // Check if output data should be saved
    if (shouldSaveOutputData())
    {
        // Check the new virtual method
        QJsonArray outputDataArray;
        for (const auto& dataPtr : _outputData)
        {
            outputDataArray.append(saveNodeData(dataPtr));
        }
        modelJson["outputData"] = outputDataArray;
        modelJson["outputDataSaved"] = true; // Add a flag to indicate output data was saved
    }
    else
    {
        modelJson["outputDataSaved"] = false; // Indicate output data was NOT saved
    }

    // Add any other common base class parameters/state here if needed.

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

    // Loading input/output port definitions (_inputPorts, _outputPorts) is typically NOT
    // done in the base class. It's the responsibility of derived classes if their ports are dynamic.
    // For static-port nodes, the ports are defined in the constructor when the node is created.

    // IMPORTANT: Assumes _inputData and _outputData vectors have ALREADY been sized
    // correctly based on the node type's static port definitions (in the constructor)
    // OR correctly sized by a derived class (like DynamicPortsNodeModel) AFTER loading
    // the dynamic port definitions.

    // Load input data values
    if (p.contains("inputData") && p["inputData"].isArray())
    {
        QJsonArray inputDataArray = p["inputData"].toArray();
        // Load up to the size of the current input data vector, ignoring excess in JSON
        int dataToLoadCount = std::min(inputDataArray.size(), (int)_inputData.size());

        for (int i = 0; i < dataToLoadCount; ++i)
        {
            _inputData[i] = loadNodeData(inputDataArray[i]);
        }
        // If JSON array was smaller, remaining _inputData elements stay as initialized (likely nullptr)
    }
    else
    {
        // If no inputData array in JSON, inputs remain as initialized (e.g., default values or nullptr)
        qWarning() << "BaseNodeDelegateModel::load: No 'inputData' array found or invalid in JSON.";
    }

    bool outputDataWasSaved = p.contains("outputDataSaved") && p["outputDataSaved"].toBool();
    bool outputDataLoadedSuccessfully = false;

    // Check if output data should have been saved and if it exists in the JSON
    if (outputDataWasSaved && shouldSaveOutputData() && p.contains("outputData") && p["outputData"].isArray())
    {
        QJsonArray outputDataArray = p["outputData"].toArray();
        // Load up to the size of the current output data vector
        int dataToLoadCount = std::min(outputDataArray.size(), (int)_outputData.size());

        for (int i = 0; i < dataToLoadCount; ++i)
        {
            _outputData[i] = loadNodeData(outputDataArray[i]);
        }
        outputDataLoadedSuccessfully = true; // Indicate successful loading attempt
        qDebug() << "BaseNodeDelegateModel::load: Output data loaded from JSON.";
    }
    else if (shouldSaveOutputData() && !outputDataWasSaved)
    {
        // Case where the node *should* save output data but it wasn't found in the JSON
        qWarning() <<
            "BaseNodeDelegateModel::load: Node configured to save output data, but 'outputData' was not found or 'outputDataSaved' is false in JSON. Outputs will be recomputed.";
    }
    else
    {
        // Case where the node is NOT configured to save output data, or JSON is invalid
        qDebug() <<
            "BaseNodeDelegateModel::load: Node not configured to save output data or JSON invalid. Outputs will be recomputed.";
    }

    // Trigger recalculation ONLY if output data was NOT successfully loaded.
    // This ensures outputs are consistent with the loaded inputs/state,
    // especially when loading outputs is skipped or fails.
    if (!outputDataLoadedSuccessfully)
    {
        processInputs();
    }
    else
    {
        qDebug() << "BaseNodeDelegateModel::load: Output data loaded, processInputs skipped.";
    }
}