#pragma once

#include "BaseNodeDelegateModel.h" // Base class
#include <memory>                       // For std::shared_ptr for registry
#include <functional>                   // For std::function in load

// Forward declare DataTypeRegistry if needed
class DataTypeRegistry;

/**
 * @brief A node delegate model inheriting state management and adding dynamic port capabilities.
 *
 * This version relies on emitting standard NodeDelegateModel signals, which are
 * listened to by the AbstractGraphModel (like the provided DataFlowGraphModel snippet).
 * It no longer needs to hold pointers to the graph model or its own NodeId.
 */
class DynamicPortsNodeModel : public BaseNodeDelegateModel
{
    Q_OBJECT

public:
    /**
     * @brief Constructor.
     * @param registry Shared pointer to the data type registry (optional, for loading/editing).
     */
    DynamicPortsNodeModel(std::shared_ptr<DataTypeRegistry> registry = nullptr);

    ~DynamicPortsNodeModel() override = default;

    // --- Metadata (Must be implemented by final concrete node) ---
    // QString caption() const override = 0;
    // QString name() const override = 0;

    // --- Port Information (Overrides base to use managed _inputPorts/_outputPorts) ---
    unsigned int nPorts(PortType portType) const override;
    QString portCaption(PortType portType, PortIndex portIndex) const override;
    NodeDataType dataType(PortType portType, PortIndex portIndex) const override;

    // --- Dynamic Port Management API (Implemented here) ---
    // API methods now emit standard signals instead of calling graph model directly.
    virtual PortIndex addPort(PortType portType, const QString &name, const NodeDataType &dataType, const QVariant &defaultValue = QVariant());
    virtual void removePort(PortType portType, PortIndex index);
    virtual bool editPort(PortType portType, PortIndex index, const QString &newName, const NodeDataType &newDataType, const QVariant &newDefaultValue);
    virtual void movePort(PortType portType, PortIndex oldIndex, PortIndex newIndex);

    // --- Computation Hook (Must be implemented by final concrete node) ---
    // void processInputs() override = 0; // Inherited pure virtual

    const std::vector<PortInfo>& getPorts(PortType portType) const;
protected:
    // Helpers remain the same
    std::vector<PortInfo>& getPortVector(PortType portType);
    const std::vector<PortInfo>& getPortVector(PortType portType) const;
    std::vector<std::shared_ptr<NodeData>>& getDataVector(PortType portType);

private:
    std::shared_ptr<DataTypeRegistry> _dataTypeRegistry; // Optional registry reference
};