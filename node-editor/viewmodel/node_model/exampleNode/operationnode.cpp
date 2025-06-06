#include "operationnode.h"

#include "../numberdata.h"

OperationNode::OperationNode()
	: m_compute_type((int)1)
{}

void OperationNode::setType(int t)
{
	m_compute_type = t;
}

unsigned int OperationNode::nPorts(PortType portType) const
{
	unsigned int result;

	if (portType == PortType::In)
		result = 2;
	else
		result = 1;

	return result;
}

NodeDataType OperationNode::dataType(PortType, PortIndex) const
{
	return NumberData().type();
}

std::shared_ptr<NodeData> OperationNode::outData(PortIndex)
{
	return std::static_pointer_cast<NodeData>(_result);
}

void OperationNode::setInData(std::shared_ptr<NodeData> data, PortIndex portIndex)
{
	auto numberData = std::dynamic_pointer_cast<NumberData>(data);

	if (!data) {
		Q_EMIT dataInvalidated(0);
	}

	if (portIndex == 0) {
		_number1 = numberData;
	}
	else {
		_number2 = numberData;
	}

	compute(m_compute_type);
}

void OperationNode::compute(int index)
{
	PortIndex const outPortIndex = 0;

	auto n1 = _number1.lock();
	auto n2 = _number2.lock();
	if (n1 && n2) {
		switch (index)
		{
		case 1:
			_result = std::make_shared<NumberData>(n1->number() + n2->number());
			break;
		case 2:
			_result = std::make_shared<NumberData>(n1->number() - n2->number());
			break;
		case 3:
			_result = std::make_shared<NumberData>(n1->number() * n2->number());
			break;
		case 4:
			if (n2->number() == 0.0) {
				_result.reset();
			}
			else {
				_result = std::make_shared<NumberData>(n1->number() / n2->number());
			}
			break;
		default:
			break;
		}

	}
	else {
		_result.reset();
	}

	Q_EMIT dataUpdated(outPortIndex);
}
