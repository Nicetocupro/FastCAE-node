#pragma once

#include "NodeStateAccessorFeature.hpp"

class InspectableFeature : public NodeStateAccessorFeature
{
public:
    InspectableFeature(BaseNodeDelegateModel* model);
    ~InspectableFeature() override = default;
    
protected:
    /**
     * @brief Shows the NodeInfoDialog.
     * @param parent Optional parent widget for the dialog.
     */
    void showNodeInfoDialog(QWidget* parent = nullptr);
};
