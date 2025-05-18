#pragma once

#include <memory>

#include "NodeStateAccessorFeature.hpp"
#include "DataTypeRegistry.hpp"

class InspectableFeature : public NodeStateAccessorFeature
{
public:
    InspectableFeature(BaseNodeDelegateModel* model, std::shared_ptr<DataTypeRegistry> registry);
    ~InspectableFeature() override = default;

    /**
     * @brief Shows the NodeInfoDialog.
     * @param parent Optional parent widget for the dialog.
     */
    void showNodeInfoDialog(QWidget* parent = nullptr);
    
    // Getter for the registry, useful for NodeInfoDialog
    std::shared_ptr<DataTypeRegistry> getRegistry() const { return _registry; }

private:
    std::shared_ptr<DataTypeRegistry> _registry;
};
