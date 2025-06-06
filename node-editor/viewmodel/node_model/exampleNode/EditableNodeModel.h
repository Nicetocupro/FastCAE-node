#pragma once

#include "viewmodel/node/DynamicPortsNodeModel.h"
#include "view/feature/EditableFeature.h"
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
    NODE_MODEL_NAME("EditableNodeModel")
public:

    explicit EditableNodeModel();
    ~EditableNodeModel() override = default;

    // --- Metadata (from BaseNodeDelegateModel) ---
    QString caption() const override;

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
};
REGISTER_NODE_MODEL(EditableNodeModel, "example");
