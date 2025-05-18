#pragma once

#include "InspectableFeature.h"
#include "BaseNodeDelegateModel.h"
#include <memory>

class InspectableNodeModel : public BaseNodeDelegateModel, InspectableFeature
{
    Q_OBJECT

public:
    /**
     * @brief Constructor.
     * @param registry Pointer to the data type registry.
     */
    explicit InspectableNodeModel(std::shared_ptr<DataTypeRegistry> registry);
    ~InspectableNodeModel() override = default;

public Q_SLOTS:
    /**
     * @brief Handles the node double-click event to show the info dialog.
     * Delegates to InspectableFeature.
     */
    void onNodeDoubleClicked() override;
};
