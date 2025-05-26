#pragma once

#include "view/feature/InspectableFeature.h"
#include "BaseNodeDelegateModel.h"
#include <memory>

class InspectableNodeModel : public BaseNodeDelegateModel, InspectableFeature
{
    Q_OBJECT

public:
    explicit InspectableNodeModel();
    ~InspectableNodeModel() override = default;

public Q_SLOTS:
    /**
     * @brief Handles the node double-click event to show the info dialog.
     * Delegates to InspectableFeature.
     */
    void onNodeDoubleClicked() override;
};
