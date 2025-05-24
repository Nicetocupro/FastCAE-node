#pragma once

#include <QtCore/QObject>
#include <QUndoStack>
#include <vector>
#include <memory>

#include "view/registry/DataTypeRegistry.h"
#include "view/registry/NodeModelRegistration.h"

using QtNodes::ConnectionId;
using QtNodes::ConnectionPolicy;
using QtNodes::NodeData;
using QtNodes::NodeDataType;
using QtNodes::NodeDelegateModel;
using QtNodes::NodeId;
using QtNodes::PortIndex;
using QtNodes::PortType;
using QtNodes::InvalidPortIndex;

/**
 * @brief 用于存储每个静态定义端口的信息。
 */
struct PortInfo
{
    QString name;
    NodeDataType dataType;
    QVariant defaultValue; // 输入端口的默认值
    ConnectionPolicy policy = ConnectionPolicy::One;
    unsigned int connectionCount = 0;

    // 构造函数
    PortInfo(QString n, NodeDataType dt, QVariant dv = QVariant())
        : name(std::move(n)), dataType(std::move(dt)), defaultValue(std::move(dv))
    {
    }

    // 默认构造（可能需要，例如用于 vector resize，但最好避免）
    PortInfo() : dataType({"invalid", ""})
    {
    }
};

/**
 * @brief 专注于状态管理（静态端口和数据）的抽象基类。
 *
 * 继承自 NodeDelegateModel，管理静态定义的输入/输出端口、
 * 输入数据存储，并为缓存的输出数据提供基本结构。
 * 它引入了计算和场景交互事件的钩子。
 * 端口结构必须在派生类的构造函数中定义。
 */
class BaseNodeDelegateModel : public NodeDelegateModel
{
    Q_OBJECT

    friend class NodeStateAccessorFeature;

public:
    BaseNodeDelegateModel();
    ~BaseNodeDelegateModel() override = default;

    QString caption() const override { return _nodeCaption; }
    void setNodeCaption(const QString& caption);

    // --- 节点元数据 (实现必须重写) ---
    QString name() const override = 0;
    // captionVisible() 在基类中已经是 virtual

    // --- 端口信息 (基于内部静态状态实现) ---
    bool portCaptionVisible(PortType, PortIndex) const override { return true; }
    QString portCaption(PortType portType, PortIndex portIndex) const override;
    unsigned int nPorts(PortType portType) const override;
    NodeDataType dataType(PortType portType, PortIndex portIndex) const override;
    // 可选: 基于 PortInfo 重写连接策略
    // ConnectionPolicy portConnectionPolicy(PortType portType, PortIndex portIndex) const override;

    virtual QWidget* embeddedWidget() override { return nullptr; }

    // --- 数据处理 ---
    /**
     * @brief 存储传入数据并触发计算。
     * 派生类可以重写以在调用基类和触发计算之前执行检查。
     */
    void setInData(std::shared_ptr<NodeData> data, PortIndex portIndex) override;

    /**
     * @brief 返回预先计算/缓存的输出数据。
     * 依赖于 processInputs() 更新了 _outputData。
     */
    std::shared_ptr<NodeData> outData(PortIndex portIndex) override;

    // --- 持久化 ---
    virtual QJsonObject save() const override;
    virtual void load(QJsonObject const& p) override;

public Q_SLOTS:
    /**
     * @brief 当节点的图形对象被点击时调用。
     * @note 这不是由 QtNodes 自动调用的。需要外部连接 BasicGraphicsScene::nodeClicked 信号。
     */
    virtual void onNodeClicked()
    {
    }

    /**
     * @brief 当节点的图形对象被双击时调用。
     * @note 这不是由 QtNodes 自动调用的。需要外部连接 BasicGraphicsScene::nodeDoubleClicked 信号。
     */
    virtual void onNodeDoubleClicked()
    {
    }

    /**
     * @brief 当鼠标悬停在节点的图形对象上时调用。
     * @param screenPos 悬停发生的屏幕位置。
     * @note 这不是由 QtNodes 自动调用的。需要外部连接 BasicGraphicsScene::nodeHovered 信号。
     */
    virtual void onNodeHovered(QPoint const screenPos)
    {
    }

    /**
     * @brief 当鼠标离开节点的图形对象时调用。
     * @note 这不是由 QtNodes 自动调用的。需要外部连接 BasicGraphicsScene::nodeHoverLeft 信号。
     */
    virtual void onNodeHoverLeft()
    {
    }

    /**
     * @brief 当在节点的图形对象上触发上下文菜单时调用。
     * @param pos 上下文菜单触发时的屏幕位置。
     * @note 这不是由 QtNodes 自动调用的。需要外部连接 BasicGraphicsScene::nodeContextMenu 信号。
     */
    virtual void onNodeContextMenu(QPointF const pos)
	{}


public Q_SLOTS:
    /**
     * @brief 当创建到此节点输入端口的连接时调用的槽。
     */
    void inputConnectionCreated(ConnectionId const& connectionId) override;
    /**
     * @brief 当删除到此节点输入端口的连接时调用的槽。
     */
    void inputConnectionDeleted(ConnectionId const& connectionId) override;
    /**
     * @brief 当从此节点输出端口创建连接时调用的槽。
     */
    void outputConnectionCreated(ConnectionId const& connectionId) override;
    /**
     * @brief 当删除从此节点输出端口的连接时调用的槽。
     */
    void outputConnectionDeleted(ConnectionId const& connectionId) override;

public Q_SLOTS:
    virtual bool undo();
    virtual bool redo();
    void clearUndoStack();

Q_SIGNALS:
    void undoRedoAvailabilityChanged(bool canUndo, bool canRedo);

protected:
    // --- 计算钩子 ---
    /**
     * @brief 需要由派生类实现的核心逻辑函数。
     * 在新输入数据到达后由 setInData 调用。
     * 应该从 _inputData 读取，执行计算，更新 _outputData,
     * 并为已更改的输出发出 dataUpdated(outputPortIndex) 信号。
     */
    virtual void processInputs() = 0; // 纯虚函数，强制派生类实现逻辑

    // --- 受保护的函数，供派生类在构造函数中调用 ---
    /**
     * @brief 派生类构造函数应在填充 _inputPorts 和 _outputPorts 后调用此函数。
     * 它会根据端口数量调整 _inputData 和 _outputData 的大小。
     */
    void initializeDataVectors();

    /**
     * @brief Determines if the node's output data should be saved and loaded.
     * Override this in derived classes if you want to persist the output state
     * instead of always recalculating it upon loading.
     * @return true if output data should be saved/loaded, false otherwise.
     * Default implementation returns false.
     */
    virtual bool shouldSaveOutputData() const { return false; }

    // To be called by derived classes or internal methods when a state change is about to occur
    // that should be part of a single undo/redo command.
    // The function passed should make the actual state changes.
    void createUndoableStateChange(std::function<void()> stateChangeFunction,
                                   const QString& commandText = QObject::tr("Node Change"));

    void createUndoableStateChange(const QJsonObject& oldState, const QJsonObject& newState,
                                   const QString& commandText = QObject::tr("Node Change"));

    // --- 内部数据存储 ---
    QString _nodeCaption;
    std::vector<PortInfo> _inputPorts;
    std::vector<PortInfo> _outputPorts;
    std::vector<std::shared_ptr<NodeData>> _inputData; // 输入数据的缓存
    std::vector<std::shared_ptr<NodeData>> _outputData; // 输出数据的缓存

    QUndoStack _undoStack; // Each node has its own undo stack
};