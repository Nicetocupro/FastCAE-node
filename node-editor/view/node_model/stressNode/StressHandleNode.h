#pragma once

#include "view/node/BaseNodeDelegateModel.h"
#include "view/type/VectorStringData.hpp"
#include "view/type/StressDataManagerData.hpp"

#include "include/StressModule/WeldStressModule.h"
#include "include/StressModule/WeldStress/IStressDataManager.h"
#include "view/feature/InspectableFeature.h"

/**
 * @brief Node for processing stress data file paths.
 * It takes VectorStringData as input, uses IStressDataManager to import,
 * and outputs StressDataManagerData.
 */
class StressHandleNode : public BaseNodeDelegateModel, public InspectableFeature
{
	NODE_MODEL_NAME("Stress Data Handler")

public:
	StressHandleNode();
	~StressHandleNode() override = default;

	void processInputs() override;

	void onNodeDoubleClicked() override
	{
		showNodeInfoDialog();
	}
};
REGISTER_NODE_MODEL(StressHandleNode, "stress")
