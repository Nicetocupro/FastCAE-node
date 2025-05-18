#pragma once

#include <memory>
#include <vector>

#include "NodeStateAccessorFeature.hpp"

// Forward declarations
class DataTypeRegistry;
class NodePortEditorDialog;
class DynamicPortsNodeModel;
class BaseNodeDelegateModel;
class QWidget;

/**
 * @brief A feature that provides the capability to edit a node's dynamic ports
 * using a NodePortEditorDialog.
 *
 * This class inherits from NodeStateAccessorFeature to access the underlying model's
 * port data and is intended to be additionally inherited by a DynamicPortsNodeModel derivative.
 * The NodePortEditorDialog will interact with this feature to make changes to the node's ports.
 */
class EditableFeature : public NodeStateAccessorFeature
{
public:
    /**
     * @brief Constructor for EditableFeature.
     * @param model Pointer to the DynamicPortsNodeModel instance this feature will be associated with.
     * This is passed to the NodeStateAccessorFeature base.
     * @param registry A shared pointer to the DataTypeRegistry, needed for the editor dialog.
     */
    EditableFeature(DynamicPortsNodeModel* model, std::shared_ptr<DataTypeRegistry> registry);
    virtual ~EditableFeature() = default;

    /**
     * @brief Opens the NodePortEditorDialog to allow editing of the node's ports.
     * @param parent Optional parent widget for the dialog.
     */
    void showPortEditorDialog(QWidget* parent = nullptr);

    /**
     * @brief Provides access to the DataTypeRegistry.
     * The NodePortEditorDialog will use this to list available data types.
     * @return Shared pointer to the DataTypeRegistry.
     */
    std::shared_ptr<DataTypeRegistry> getRegistry() const;

    /**
     * @brief Provides access to the underlying DynamicPortsNodeModel instance.
     * The NodePortEditorDialog will use this to call methods for adding,
     * removing, or editing ports (e.g., addPort, removePort from DynamicPortsNodeModel).
     * @return Pointer to the DynamicPortsNodeModel instance.
     */
    DynamicPortsNodeModel* getDynamicPortsNodeModel() const;

    /**
     * @brief Retrieves the list of port information for a given port type.
     * This uses the accessors inherited from NodeStateAccessorFeature.
     * @param portType The type of ports to retrieve (In or Out).
     * @return A constant reference to the vector of PortInfo for the specified port type.
     */
    const std::vector<PortInfo>& getPorts(QtNodes::PortType portType) const;

protected:
    // Stores the data type registry for use by the editor dialog.
    std::shared_ptr<DataTypeRegistry> _registry;
};
