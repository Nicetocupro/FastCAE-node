#pragma once

#include "viewmodel/node/BaseNodeDelegateModel.h"
#include "model/StressDataManagerData.hpp"

/**
 * @brief Node for receiving processed stress data.
 * This node takes StressDataManagerData as input and serves as an output/display node.
 */
class StressOutputNode : public BaseNodeDelegateModel
{
	NODE_MODEL_NAME("Stress Data Output")

public:
	StressOutputNode();
	~StressOutputNode() override = default;

	void processInputs() override;
};
REGISTER_NODE_MODEL(StressOutputNode, "stress")
