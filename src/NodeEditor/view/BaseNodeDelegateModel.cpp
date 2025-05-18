#include "BaseNodeDelegateModel.h"

#include <QtCore/QJsonArray>
#include <QtCore/QJsonObject>
#include <QDebug>

BaseNodeDelegateModel::BaseNodeDelegateModel()
{
    // 构造函数现在不做端口相关的初始化
    // _inputPorts, _outputPorts 由派生类填充
    // _inputData, _outputData 由 initializeDataVectors 初始化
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
            _inputData[portIndex] = data;

            // 触发派生类实现的计算逻辑
            processInputs();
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

// --- 持久化 ---
QJsonObject BaseNodeDelegateModel::save() const
{
    QJsonObject modelJson = NodeDelegateModel::save();
    return modelJson;
}

void BaseNodeDelegateModel::load(QJsonObject const& p)
{
    // 只加载 NodeDelegateModel 基类的属性
    NodeDelegateModel::load(p);

    // 清除旧的运行时数据状态（输入/输出缓存），因为连接和数据流会重新建立
    std::fill(_inputData.begin(), _inputData.end(), nullptr);
    std::fill(_outputData.begin(), _outputData.end(), nullptr);

    // Also reset output for consistency
    for(auto& port : _inputPorts) { port.connectionCount = 0; }
    for(auto& port : _outputPorts) { port.connectionCount = 0; }
}

void BaseNodeDelegateModel::inputConnectionCreated(const ConnectionId& connectionId)
{
    qDebug() << caption() << ": Input connection created - " << connectionId.outNodeId << ":" << connectionId.outPortIndex << "->" << connectionId.inPortIndex;
    PortIndex inPortIndex = connectionId.inPortIndex;

    if (static_cast<size_t>(inPortIndex) < _inputPorts.size()) {
        _inputPorts[inPortIndex].connectionCount++;
        qDebug() << "  Input Port" << inPortIndex << "connection count:" << _inputPorts[inPortIndex].connectionCount;
    } else {
        qWarning() << "  Invalid input port index" << inPortIndex << "in inputConnectionCreated.";
    }
}

void BaseNodeDelegateModel::inputConnectionDeleted(const ConnectionId& connectionId)
{
    qDebug() << caption() << ": Input connection deleted - " << connectionId.outNodeId << ":" << connectionId.outPortIndex << "->" << connectionId.inPortIndex;
    PortIndex inPortIndex = connectionId.inPortIndex;
    
    // Check index validity
    if (static_cast<size_t>(inPortIndex) < _inputPorts.size()) {
        if (_inputPorts[inPortIndex].connectionCount > 0) {
             _inputPorts[inPortIndex].connectionCount--; // Decrement count
        } else {
             // This shouldn't happen if signals are balanced, but good to note.
             qWarning() << "  Input Port" << inPortIndex << "connection count already zero before delete signal.";
        }
        qDebug() << "  Input Port" << inPortIndex << "connection count:" << _inputPorts[inPortIndex].connectionCount;

        // Invalidate data and recompute ONLY if it becomes completely disconnected (count is 0)
        if (_inputPorts[inPortIndex].connectionCount == 0) {
             if (static_cast<size_t>(inPortIndex) < _inputData.size() && _inputData[inPortIndex] != nullptr) {
                _inputData[inPortIndex].reset(); // Invalidate data
                processInputs(); // Recompute with missing data
                qDebug() << "  Input Port" << inPortIndex << "became disconnected. Data invalidated and recomputed.";
             }
        }
    } else {
         qWarning() << "  Invalid input port index" << inPortIndex << "in inputConnectionDeleted.";
    }
}

void BaseNodeDelegateModel::outputConnectionCreated(const ConnectionId& connectionId)
{
    qDebug() << caption() << ": Output connection created - " << connectionId.outPortIndex << "->" << connectionId.inNodeId << ":" << connectionId.inPortIndex;
    PortIndex outPortIndex = connectionId.outPortIndex;
    
    if (static_cast<size_t>(outPortIndex) < _outputPorts.size()) {
         _outputPorts[outPortIndex].connectionCount++;
         qDebug() << "  Output Port" << outPortIndex << "connection count:" << _outputPorts[outPortIndex].connectionCount;
    } else {
         qWarning() << "  Invalid output port index" << outPortIndex << "in outputConnectionCreated.";
    }
}

void BaseNodeDelegateModel::outputConnectionDeleted(const ConnectionId& connectionId)
{
    qDebug() << caption() << ": Output connection deleted - " << connectionId.outPortIndex << "->" << connectionId.inNodeId << ":" << connectionId.inPortIndex;
     PortIndex outPortIndex = connectionId.outPortIndex;
    
     // Check index validity
    if (static_cast<size_t>(outPortIndex) < _outputPorts.size()) {
        if (_outputPorts[outPortIndex].connectionCount > 0) {
            _outputPorts[outPortIndex].connectionCount--; // Decrement count
        } else {
            qWarning() << "  Output Port" << outPortIndex << "connection count already zero before delete signal.";
        }
         qDebug() << "  Output Port" << outPortIndex << "connection count:" << _outputPorts[outPortIndex].connectionCount;
    } else {
         qWarning() << "  Invalid output port index" << outPortIndex << "in outputConnectionDeleted.";
    }
}