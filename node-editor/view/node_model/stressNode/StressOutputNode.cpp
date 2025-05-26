#include "StressOutputNode.h"

StressOutputNode::StressOutputNode()
	: BaseNodeDelegateModel()
{
	_nodeCaption = QStringLiteral("Stress Data Output");

	// This node takes StressDataManagerData as input
	_inputPorts = {
		{"1", StressDataManagerData::Type},
	};

	initializeDataVectors();
}

void StressOutputNode::processInputs()
{
	// This node simply receives data; it does not perform further processing or output.
	// You could add logic here to display the received StressDataManagerData in a UI,
	// or trigger further actions based on its content.
	qDebug() << "StressOutputNode: processInputs called (empty implementation).";



	std::shared_ptr<QtNodes::NodeData> inputNodeData = _inputData[0];
	std::shared_ptr<StressDataManagerData> managerData =
		std::dynamic_pointer_cast<StressDataManagerData>(inputNodeData);

	if (managerData && managerData->value())
	{
		qDebug() << "StressOutputNode: Received StressDataManagerData. Manager pointer:" << managerData->toString();
		// You can now interact with managerData->value() to e.g., display data
	}
	else
	{
		qDebug() << "StressOutputNode: No valid StressDataManagerData input.";
	}
}
