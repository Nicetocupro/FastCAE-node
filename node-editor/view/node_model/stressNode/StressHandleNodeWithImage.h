#pragma once

#include "view/node/BaseNodeDelegateModel.h"
#include "view/type/VectorStringData.hpp"
#include "view/type/StressDataManagerData.hpp"

#include "include/StressModule/WeldStressModule.h"
#include "include/StressModule/WeldStress/IStressDataManager.h"
#include "view/feature/InspectableFeature.h"
#include "view/feature/ImageDisplayFeature.h"

/**
 * @brief Node for processing stress data file paths, with an added image display.
 * It takes VectorStringData as input, uses IStressDataManager to import,
 * and outputs StressDataManagerData.
 */
class StressHandleNodeWithImage : public BaseNodeDelegateModel,
                                  public InspectableFeature,
                                  public ImageDisplayFeature
{
    NODE_MODEL_NAME("Stress Data Handler (Image)")

public:
    StressHandleNodeWithImage();
    ~StressHandleNodeWithImage() override = default;

    // Overrides from BaseNodeDelegateModel
    void processInputs() override;

    void onNodeDoubleClicked() override
    {
        showNodeInfoDialog();
    }

    virtual bool resizable() const override
    {
        return true; // Allow resizing of the node to fit the image
    }

    // Returns the widget to be embedded in the node.
    // This will typically be the QLabel managed by ImageDisplayFeature.
    QWidget* embeddedWidget() override;

    // Event filter to handle events for embedded widgets (e.g., image label resizing).
    bool eventFilter(QObject* object, QEvent* event) override;

private:
    // Helper to initialize features (like setting image, installing event filter)
    void initializeFeatures();
};

// Register the new node model with a distinct category or name
REGISTER_NODE_MODEL(StressHandleNodeWithImage, "stress-image")
