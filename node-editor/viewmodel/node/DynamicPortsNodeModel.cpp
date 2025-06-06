#include "DynamicPortsNodeModel.h"
#include "viewmodel/registry/DataTypeRegistry.h"

#include <QtCore/QJsonArray>
#include <QDebug>

DynamicPortsNodeModel::DynamicPortsNodeModel() : BaseNodeDelegateModel()
{
}

// --- Port Information Overrides (Implementations remain the same) ---
std::vector<PortInfo>& DynamicPortsNodeModel::getPortVector(PortType portType)
{
    return (portType == PortType::In) ? _inputPorts : _outputPorts;
}

const std::vector<PortInfo>& DynamicPortsNodeModel::getPortVector(PortType portType) const
{
    return (portType == PortType::In) ? _inputPorts : _outputPorts;
}

std::vector<std::shared_ptr<NodeData>>& DynamicPortsNodeModel::getDataVector(PortType portType)
{
    return (portType == PortType::In) ? _inputData : _outputData;
}

unsigned int DynamicPortsNodeModel::nPorts(PortType portType) const
{
    return static_cast<unsigned int>(getPortVector(portType).size());
}

QString DynamicPortsNodeModel::portCaption(PortType portType, PortIndex portIndex) const
{
    const auto& ports = getPortVector(portType);
    if (portIndex >= 0 && static_cast<size_t>(portIndex) < ports.size())
    {
        return ports[portIndex].name;
    }
    // Optionally add a qWarning here
    return QString();
}

NodeDataType DynamicPortsNodeModel::dataType(PortType portType, PortIndex portIndex) const
{
    const auto& ports = getPortVector(portType);
    if (portIndex >= 0 && static_cast<size_t>(portIndex) < ports.size())
    {
        return ports[portIndex].dataType;
    }
    // Optionally add a qWarning here
    return {"invalid", "Invalid"};
}

// --- Dynamic Port Management API Implementation (Modified Signals) ---

PortIndex DynamicPortsNodeModel::addPort(PortType portType, const QString& name, const NodeDataType& dataType,
                                         const QVariant& defaultValue)
{
    if (dataType.id == "invalid")
    {
        qWarning() << caption() << ": Attempted to add port '" << name << "' with invalid data type.";
        return InvalidPortIndex;
    }

    std::vector<PortInfo>& ports = getPortVector(portType);
    std::vector<std::shared_ptr<NodeData>>& dataVec = getDataVector(portType);
    PortIndex newIndex = static_cast<PortIndex>(ports.size());

    // 1. Emit standard signal BEFORE changing data
    Q_EMIT portsAboutToBeInserted(portType, newIndex, newIndex);

    // 2. Modify internal state
    ports.emplace_back(name, dataType, defaultValue);
    dataVec.resize(ports.size());

    for (auto port : ports)
    {
        qDebug() << port.name << "   ";
    }

    // 3. Emit standard signal AFTER changing data
    Q_EMIT portsInserted();

    // 4. Signal general update if needed for visual refresh beyond port add/remove
    Q_EMIT nodeUpdated();

    qDebug() << caption() << ": Added" << (portType == PortType::In ? "input" : "output") << "port" << newIndex << "'"
        << name << "'";
    return newIndex;
}

void DynamicPortsNodeModel::removePort(PortType portType, PortIndex index)
{
    std::vector<PortInfo>& ports = getPortVector(portType);
    std::vector<std::shared_ptr<NodeData>>& dataVec = getDataVector(portType);

    if (index < 0 || static_cast<size_t>(index) >= ports.size())
    {
        qWarning() << caption() << ": Attempted to remove invalid port index" << index;
        return;
    }

    // --- Connection Handling ---
    // Relies entirely on the GraphModel listening to portsAboutToBeDeleted signal.

    // 1. Emit standard signal BEFORE changing data
    Q_EMIT portsAboutToBeDeleted(portType, index, index);

    // 2. Modify internal state
    QString removedName = ports[index].name;
    ports.erase(ports.begin() + index);
    if (static_cast<size_t>(index) < dataVec.size())
    {
        dataVec.erase(dataVec.begin() + index);
    }
    else
    {
        qWarning() << caption() << ": Data vector size mismatch during removePort for index" << index;
        dataVec.resize(ports.size());
    }

    // 3. Emit standard signal AFTER changing data
    Q_EMIT portsDeleted();

    Q_EMIT nodeUpdated();

    qDebug() << caption() << ": Removed" << (portType == PortType::In ? "input" : "output") << "port" << index << "'" <<
        removedName << "'";
}

bool DynamicPortsNodeModel::editPort(PortType portType, PortIndex index, const QString& newName,
                                     const NodeDataType& newDataType, const QVariant& newDefaultValue)
{
    std::vector<PortInfo>& ports = getPortVector(portType);
    std::vector<std::shared_ptr<NodeData>>& dataVec = getDataVector(portType); // Get dataVec for potential reset

    if (index < 0 || static_cast<size_t>(index) >= ports.size())
    {
        qWarning() << caption() << ": Attempted to edit invalid port index" << index;
        return false;
    }
    if (newDataType.id == "invalid")
    {
        qWarning() << caption() << ": Attempted to edit port" << index << "to an invalid data type.";
        return false;
    }

    QString oldName = ports[index].name; // For logging

    // Check if anything actually changed
    bool nameChanged = (ports[index].name != newName);
    bool typeChanged = (ports[index].dataType.id != newDataType.id);
    bool defaultChanged = (ports[index].defaultValue != newDefaultValue);
    bool changed = nameChanged || typeChanged || defaultChanged;

    if (typeChanged)
    {
        // --- Simulate Delete ---
        // 1. Emit standard signal BEFORE "removing" (conceptually)
        Q_EMIT portsAboutToBeDeleted(portType, index, index);
        // 2. Emit standard signal AFTER "removing" (conceptually)
        Q_EMIT portsDeleted(); // Listeners should react to this delete

        // --- Modify internal state for the "new" port ---
        ports[index].name = newName;
        ports[index].dataType = newDataType;
        ports[index].defaultValue = newDefaultValue;

        if (static_cast<size_t>(index) < dataVec.size())
        {
            dataVec[index].reset(); // Reset the data for the "new" port type
        }

        // --- Simulate Insert ---
        // 3. Emit standard signal BEFORE "inserting" the modified port
        Q_EMIT portsAboutToBeInserted(portType, index, index);
        // 4. Emit standard signal AFTER "inserting" the modified port
        Q_EMIT portsInserted(); // Listeners should react to this insert

        // 5. Signal general update
        Q_EMIT nodeUpdated();

        qWarning() << caption() << ": Port" << index <<
            "type changed during edit. GraphModel should validate/remove connections if necessary based on new type.";
    }
    else if (changed)
    {
        ports[index].name = newName;
        ports[index].defaultValue = newDefaultValue;
        Q_EMIT nodeUpdated();
    }

    qDebug() << caption() << ": Edited (via delete/insert simulation)"
        << (portType == PortType::In ? "input" : "output") << "port" << index
        << "(old name: '" << oldName << "', new name: '" << newName << "')";

    return changed;
}

void DynamicPortsNodeModel::movePort(PortType portType, PortIndex oldIndex, PortIndex newIndex)
{
    std::vector<PortInfo>& ports = getPortVector(portType);
    std::vector<std::shared_ptr<NodeData>>& dataVec = getDataVector(portType);
    size_t count = ports.size();

    if (oldIndex < 0 || static_cast<size_t>(oldIndex) >= count ||
        newIndex < 0 || static_cast<size_t>(newIndex) >= count ||
        // newIndex can be == count for appending, but here it's within current bounds
        oldIndex == newIndex)
    {
        // qWarning() << caption() << ": Invalid indices for movePort (" << oldIndex << "->" << newIndex << ")"; // Already logged
        return;
    }

    // --- Simulate Delete from oldIndex ---
    // 1. Store the data of the port being moved
    PortInfo movedPortInfo = ports[oldIndex]; // Make a copy
    std::shared_ptr<NodeData> movedData =
        (static_cast<size_t>(oldIndex) < dataVec.size()) ? dataVec[oldIndex] : nullptr; // Make a copy

    // 2. Emit signal BEFORE removing from oldIndex
    Q_EMIT portsAboutToBeDeleted(portType, oldIndex, oldIndex);

    // 3. Modify internal state: Remove from oldIndex
    ports.erase(ports.begin() + oldIndex);
    if (static_cast<size_t>(oldIndex) < dataVec.size()) // dataVec size might already be different if previously smaller
    {
        dataVec.erase(dataVec.begin() + oldIndex);
    }
    // If dataVec was smaller than ports vector, erasing from ports might make them equal or dataVec still smaller.
    // Ensure dataVec is consistent with ports vector after erase, though ideally they should always match.
    if (dataVec.size() != ports.size())
    {
        qWarning() << caption() << ": dataVec size mismatch after erasing for movePort. Resizing.";
        dataVec.resize(ports.size());
        // Resize to maintain consistency, new elements are default-constructed (nullptr for shared_ptr)
    }


    // 4. Emit signal AFTER removing from oldIndex
    Q_EMIT portsDeleted(); // Listeners react to this deletion, indices after oldIndex shift up.

    // --- Simulate Insert at newIndex ---
    // Note: newIndex here is the index in the list *after* the deletion.
    // If the original newIndex was > oldIndex, it effectively becomes newIndex-1.
    // If the original newIndex was < oldIndex, it remains newIndex.
    // The std::vector::insert will handle placement correctly based on the iterator.
    // However, the `newIndex` parameter to the signal should be the final target index.
    // Let's assume `newIndex` passed to the function is the *target index in the final configuration*.
    // The `portsAboutToBeInserted` signal expects the index where insertion will happen in the *current state* of the vector.

    PortIndex actualInsertionIndex = newIndex;
    // If original newIndex was after the removed oldIndex, it effectively shifts left by one.
    // This logic for actualInsertionIndex is for inserting into the vector.
    // The signals should use the logical newIndex the user expects.
    // For simplicity in signals, we use `newIndex` as the final destination index.
    // The model view or listeners need to be robust to this.

    // 5. Emit signal BEFORE inserting at newIndex
    Q_EMIT portsAboutToBeInserted(portType, newIndex, newIndex); // Signal the logical newIndex

    // 6. Modify internal state: Insert at newIndex
    ports.insert(ports.begin() + newIndex, std::move(movedPortInfo)); // Use logical newIndex for insertion
    if (static_cast<size_t>(newIndex) <= dataVec.size()) // Check with <= because insert can be at .end()
    {
        dataVec.insert(dataVec.begin() + newIndex, std::move(movedData));
    }
    else // Should not happen if ports and dataVec are kept in sync and newIndex is valid for ports
    {
        qWarning() << caption() <<
            ": dataVec size too small for inserting at newIndex during movePort. Appending and resizing.";
        dataVec.push_back(std::move(movedData)); // Append if index is out of bounds but should be last
        dataVec.resize(ports.size()); // Ensure consistency
    }
    if (dataVec.size() != ports.size())
    {
        // Final consistency check
        qWarning() << caption() << ": dataVec size mismatch after inserting for movePort. Resizing.";
        dataVec.resize(ports.size());
    }

    // 7. Emit signal AFTER inserting at newIndex
    Q_EMIT portsInserted();

    // 8. Signal general update
    Q_EMIT nodeUpdated();

    qDebug() << caption() << ": Moved (via delete/insert simulation)"
        << (portType == PortType::In ? "input" : "output") << "port from" << oldIndex
        << "to" << newIndex;
}

// Helper function for NodeDataType to QJsonObject conversion
QJsonObject nodeDataTypeToJson(const QtNodes::NodeDataType& type)
{
    QJsonObject obj;
    obj["id"] = type.id;
    obj["name"] = type.name;
    return obj;
}

// Helper function for QJsonObject to NodeDataType conversion
QtNodes::NodeDataType jsonToNodeDataType(const QJsonObject& obj)
{
    return {obj["id"].toString(), obj["name"].toString()};
}

// Helper function for PortInfo to QJsonObject conversion
QJsonObject portInfoToJson(const PortInfo& info)
{
    QJsonObject obj;
    obj["name"] = info.name;
    obj["dataType"] = nodeDataTypeToJson(info.dataType);
    if (info.defaultValue.isValid())
    {
        obj["defaultValue"] = QJsonValue::fromVariant(info.defaultValue);
    }
    // policy and connectionCount are runtime state and not typically persisted with the node definition
    return obj;
}

// Helper function for QJsonObject to PortInfo conversion
PortInfo jsonToPortInfo(const QJsonObject& obj)
{
    QString name = obj["name"].toString();
    QtNodes::NodeDataType dataType = jsonToNodeDataType(obj["dataType"].toObject());
    QVariant defaultValue = obj["defaultValue"].toVariant();
    return PortInfo(name, dataType, defaultValue);
}

QJsonObject DynamicPortsNodeModel::save() const
{
    // Call the base class save method first to save caption and data
    QJsonObject modelJson = BaseNodeDelegateModel::save();

    // Now, add the dynamic port definitions
    QJsonArray inputPortsArray;
    for (const auto& portInfo : _inputPorts)
    {
        inputPortsArray.append(portInfoToJson(portInfo));
    }
    modelJson["dynamicInputPorts"] = inputPortsArray; // Use a distinct key

    QJsonArray outputPortsArray;
    for (const auto& portInfo : _outputPorts)
    {
        outputPortsArray.append(portInfoToJson(portInfo));
    }
    modelJson["dynamicOutputPorts"] = outputPortsArray; // Use a distinct key

    qDebug() << "DynamicPortsNodeModel saved state.";
    qDebug() << "DynamicPortsNodeModel::save" << modelJson;
    return modelJson;
}

void DynamicPortsNodeModel::load(QJsonObject const& p)
{
    // load the dynamic port definitions
    _inputPorts.clear();
    if (p.contains("dynamicInputPorts") && p["dynamicInputPorts"].isArray())
    {
        QJsonArray inputPortsArray = p["dynamicInputPorts"].toArray();
        _inputPorts.reserve(inputPortsArray.size());
        for (const QJsonValue val : inputPortsArray)
        {
            if (val.isObject())
            {
                _inputPorts.push_back(jsonToPortInfo(val.toObject()));
            }
            else
            {
                qWarning() << "DynamicPortsNodeModel::load: Invalid dynamic input port entry in JSON.";
            }
        }
    }
    else
    {
        qWarning() <<
            "DynamicPortsNodeModel::load: No 'dynamicInputPorts' array found or invalid in JSON. Using default ports.";
    }

    _outputPorts.clear();
    if (p.contains("dynamicOutputPorts") && p["dynamicOutputPorts"].isArray())
    {
        QJsonArray outputPortsArray = p["dynamicOutputPorts"].toArray();
        _outputPorts.reserve(outputPortsArray.size());
        for (const QJsonValue val : outputPortsArray)
        {
            if (val.isObject())
            {
                _outputPorts.push_back(jsonToPortInfo(val.toObject()));
            }
            else
            {
                qWarning() << "DynamicPortsNodeModel::load: Invalid dynamic output port entry in JSON.";
            }
        }
    }
    else
    {
        qWarning() <<
            "DynamicPortsNodeModel::load: No 'dynamicOutputPorts' array found or invalid in JSON. Using default ports.";
    }

    // IMPORTANT: After loading dynamic ports, re-initialize data vectors
    // This resizes _inputData and _outputData to match the newly loaded ports.
    // It also attempts to set default values for loaded input ports.
    initializeDataVectors();

    // Now, call the base class's load method.
    // At this point, _inputData and _outputData are already correctly sized.
    // BaseNodeDelegateModel::load will then load the caption and the actual
    // NodeData values into the prepared _inputData and _outputData vectors.
    BaseNodeDelegateModel::load(p);

    qDebug() << "DynamicPortsNodeModel loaded state.";
}


#if 0
void DynamicPortsNodeModel::swapPort(PortType portType, PortIndex index1, PortIndex index2)
{
    std::vector<PortInfo>& current_ports = getPortVector(portType);
    std::vector<std::shared_ptr<NodeData>>& current_data_vec = getDataVector(portType);

    size_t count = current_ports.size();

    // 1. 验证索引
    if (index1 < 0 || static_cast<size_t>(index1) >= count ||
        index2 < 0 || static_cast<size_t>(index2) >= count ||
        index1 == index2)
    {
        qWarning() << caption() << ": Invalid indices for swapPort (" << index1 << "<->" << index2 << "). No action taken.";
        return;
    }

    // 2. 执行内部状态的交换
    // 交换 PortInfo
    std::swap(current_ports[index1], current_ports[index2]);

    // 交换 NodeData
    // 首先确保 data vector 与 ports vector 大小一致，以防万一
    // （理想情况下，它们的大小应该始终通过其他操作保持同步）
    if (current_data_vec.size() != current_ports.size())
    {
        qWarning() << caption() << ": Data vector size (" << current_data_vec.size()
                   << ") does not match ports vector size (" << current_ports.size()
                   << ") before swapPort. Resizing data vector. This may indicate an issue elsewhere.";
        current_data_vec.resize(current_ports.size()); // 用默认值 (nullptr for shared_ptr) 填充
    }

    // 现在可以安全地交换 data_vec 中的元素，因为大小已经同步，并且索引是有效的
    std::swap(current_data_vec[index1], current_data_vec[index2]);

    // 3. 发射信号通知数据变化
    // 通知模型数据在 index1 处已更新
    Q_EMIT dataUpdated(index1);
    // 通知模型数据在 index2 处已更新
    Q_EMIT dataUpdated(index2);

    Q_EMIT nodeUpdated();

    qDebug() << caption() << ": Swapped" << (portType == PortType::In ? "input" : "output")
             << "ports at indices" << index1 << "and" << index2;
}
#endif
