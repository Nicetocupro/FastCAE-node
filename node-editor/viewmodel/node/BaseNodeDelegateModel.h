#pragma once

#include <QtCore/QObject>
#include <QUndoStack>
#include <vector>
#include <memory>
#include <QMenu>

#include "viewmodel/registry/DataTypeRegistry.h"
#include "viewmodel/registry/NodeModelRegistration.h"

class NodePropertyEditor;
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
 * @brief Used to store information for each statically defined port.
 */
struct PortInfo
{
    QString name;
    NodeDataType dataType;
    QVariant defaultValue; // Default value for input ports
    ConnectionPolicy policy = ConnectionPolicy::One;
    unsigned int connectionCount = 0;

    // Constructor
    PortInfo(QString n, NodeDataType dt, QVariant dv = QVariant())
        : name(std::move(n)), dataType(std::move(dt)), defaultValue(std::move(dv))
    {
    }

    // Default constructor (might be needed, e.g., for vector resize, but better to avoid)
    PortInfo() : dataType({"invalid", ""})
    {
    }
};

/**
 * @brief Abstract base class focused on state management (static ports and data).
 *
 * Inherits from NodeDelegateModel, managing statically defined input/output ports,
 * input data storage, and providing a basic structure for cached output data.
 * It introduces hooks for computation and scene interaction events.
 * The port structure must be defined in the derived class constructor.
 */
class BaseNodeDelegateModel : public NodeDelegateModel
{
    Q_OBJECT

    friend class NodeStateAccessor;

public:
    BaseNodeDelegateModel();
    ~BaseNodeDelegateModel() override = default;

    QString caption() const override { return _nodeCaption; }
    void setNodeCaption(const QString& caption);

    QString name() const override = 0;
    // captionVisible() is already virtual in the base class

    // --- Port Information (implemented based on internal static state) ---
    bool portCaptionVisible(PortType, PortIndex) const override { return true; }
    QString portCaption(PortType portType, PortIndex portIndex) const override;
    unsigned int nPorts(PortType portType) const override;
    NodeDataType dataType(PortType portType, PortIndex portIndex) const override;
    // Optional: Override connection policy based on PortInfo
    // ConnectionPolicy portConnectionPolicy(PortType portType, PortIndex portIndex) const override;

    virtual QWidget* embeddedWidget() override { return nullptr; }

    /**
     * @brief Stores incoming data and triggers computation.
     * Derived classes can override to perform checks before calling the base class and triggering computation.
     */
    void setInData(std::shared_ptr<NodeData> data, PortIndex portIndex) override;

    /**
     * @brief Returns pre-computed/cached output data.
     * Depends on processInputs() updating _outputData.
     */
    std::shared_ptr<NodeData> outData(PortIndex portIndex) override;

    virtual QJsonObject save() const override;
    virtual void load(QJsonObject const& p) override;

	QtNodes::NodeShape shape() const override
	{
	    return QtNodes::FunctionNode;
	}

public Q_SLOTS:
    /**
     * @brief Called when the node's graphical object is clicked.
     * @note This is not automatically called by QtNodes. Requires external connection to BasicGraphicsScene::nodeClicked signal.
     */
    virtual void onNodeClicked()
    {
    }

    /**
     * @brief Called when the node's graphical object is double-clicked.
     * @note This is not automatically called by QtNodes. Requires external connection to BasicGraphicsScene::nodeDoubleClicked signal.
     */
    virtual void onNodeDoubleClicked();

    /**
     * @brief Called when the mouse hovers over the node's graphical object.
     * @param screenPos The screen position where the hover occurred.
     * @note This is not automatically called by QtNodes. Requires external connection to BasicGraphicsScene::nodeHovered signal.
     */
    virtual void onNodeHovered(QPoint const screenPos)
    {
    }

    /**
     * @brief Called when the mouse leaves the node's graphical object.
     * @note This is not automatically called by QtNodes. Requires external connection to BasicGraphicsScene::nodeHoverLeft signal.
     */
    virtual void onNodeHoverLeft()
    {
    }

    /**
     * @brief Called when a context menu is triggered on the node's graphical object.
     * @param pos The screen position where the context menu was triggered.
     * @note This is not automatically called by QtNodes. Requires external connection to BasicGraphicsScene::nodeContextMenu signal.
     */
    virtual void onNodeContextMenu(QPointF const pos);


public Q_SLOTS:
    /**
     * @brief Slot called when a connection to an input port of this node is created.
     */
    void inputConnectionCreated(ConnectionId const& connectionId) override;
    /**
     * @brief Slot called when a connection to an input port of this node is deleted.
     */
    void inputConnectionDeleted(ConnectionId const& connectionId) override;
    /**
     * @brief Slot called when a connection from an output port of this node is created.
     */
    void outputConnectionCreated(ConnectionId const& connectionId) override;
    /**
     * @brief Slot called when a connection from an output port of this node is deleted.
     */
    void outputConnectionDeleted(ConnectionId const& connectionId) override;

public Q_SLOTS:
    virtual bool undo();
    virtual bool redo();
    void clearUndoStack();

Q_SIGNALS:
    void undoRedoAvailabilityChanged(bool canUndo, bool canRedo);
	void showNodePropertiesRequested(BaseNodeDelegateModel* model);

protected:
    /**
     * @brief Core logic function that needs to be implemented by derived classes.
     * Called by setInData after new input data arrives.
     * Should read from _inputData, perform computations, update _outputData,
     * and emit dataUpdated(outputPortIndex) for changed outputs.
     */
    virtual void processInputs() = 0; // Pure virtual function, forces derived classes to implement logic

    /**
     * @brief Derived class constructors should call this function after populating _inputPorts and _outputPorts.
     * It resizes _inputData and _outputData according to the number of ports.
     */
    void initializeDataVectors();

	/**
	 * @brief Determines if the data for a specific port should be saved and loaded.
	 * Override this in derived classes to specify which individual port data should be persisted.
	 * @param portType The type of the port (Input or Output).
	 * @param portIndex The index of the port. Use InvalidPortIndex (-1) to query the overall saving policy for the given port type.
	 * @return true if the data for the specified port (or any port of the given type if portIndex is InvalidPortIndex) should be saved/loaded, false otherwise.
	 * Default implementation returns false for all ports.
	 */
	virtual bool shouldSavePortData(PortType portType, PortIndex portIndex) const
	{
		Q_UNUSED(portType);
		Q_UNUSED(portIndex);
		return false; // Default: no port data is saved unless overridden.
	}

	/**
	 * @brief Provides a default context menu for the node.
	 * Derived classes can override this method to add custom actions.
	 *
	 * @param parent The parent widget for the menu (e.g., the scene's view or graphics item).
	 * @return A QMenu pointer. The caller is responsible for executing and deleting it.
	 */
	virtual QMenu* getContextMenu(QWidget* parent);

    // To be called by derived classes or internal methods when a state change is about to occur
    // that should be part of a single undo/redo command.
    // The function passed should make the actual state changes.
    void createUndoableStateChange(std::function<void()> stateChangeFunction,
                                   const QString& commandText = QObject::tr("Node Change"));

    void createUndoableStateChange(const QJsonObject& oldState, const QJsonObject& newState,
                                   const QString& commandText = QObject::tr("Node Change"));

    // --- Internal Data Storage ---
    QString _nodeCaption;
    std::vector<PortInfo> _inputPorts;
    std::vector<PortInfo> _outputPorts;
    std::vector<std::shared_ptr<NodeData>> _inputData; // Cache of input data
    std::vector<std::shared_ptr<NodeData>> _outputData; // Cache of output data

    QUndoStack _undoStack; // Each node has its own undo stack
};
