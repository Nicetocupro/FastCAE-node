#pragma once

#include "viewmodel/node/BaseNodeDelegateModel.h"
#include "model/VectorStringData.hpp"
#include "model/StressDataManagerData.hpp"

#include "include/StressModule/WeldStressModule.h"
#include "include/StressModule/WeldStress/IStressDataManager.h"

/**
 * @brief Node for processing stress data file paths.
 * It takes VectorStringData as input, uses IStressDataManager to import,
 * and outputs StressDataManagerData.
 */
class StressHandleNode : public BaseNodeDelegateModel
{
	NODE_MODEL_NAME("Stress Data Handler")

public:
	StressHandleNode();
	~StressHandleNode() override = default;

	void processInputs() override;
};
REGISTER_NODE_MODEL(StressHandleNode, "stress")
