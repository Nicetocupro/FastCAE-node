#pragma once

#include "DynamicPortsNodeModel.h"
#include "EditableFeature.h"
#include <memory>

// Forward declaration
class DataTypeRegistry;

/**
 * @brief A concrete node model that supports dynamic addition/removal of ports
 * via an editor dialog.
 *
 * It inherits from DynamicPortsNodeModel to manage dynamic ports and from
 * EditableFeature to provide the UI interaction for editing these ports.
 */
class EditableNodeModel : public DynamicPortsNodeModel, public EditableFeature
{
    Q_OBJECT

public:
    /**
     * @brief Constructor.
     * @param registry A shared pointer to the DataTypeRegistry, used for port type information.
     */
    explicit EditableNodeModel(std::shared_ptr<DataTypeRegistry> registry);
    ~EditableNodeModel() override = default;

    // --- Metadata (from BaseNodeDelegateModel) ---
    QString caption() const override;
    QString name() const override; // Unique type name for the registry

    // --- Computation logic (from BaseNodeDelegateModel) ---
    /**
     * @brief Processes input data to produce output data.
     * This must be implemented by concrete node models.
     */
    void processInputs() override;

    // --- Interaction Hooks (from BaseNodeDelegateModel) ---
    /**
     * @brief Handles the node double-click event.
     * Overridden to use the EditableFeature to show the port editor dialog.
     */
    void onNodeDoubleClicked() override;

private:
    // No longer needs its own _dataTypeRegistry pointer as it's managed
    // by DynamicPortsNodeModel and EditableFeature bases.
};
