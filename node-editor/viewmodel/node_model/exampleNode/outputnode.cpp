#include "outputnode.h"

#include <qlabel.h>

#include "../numberdata.h"

OutputNode::OutputNode()
	: _label{ nullptr }
{}

unsigned int OutputNode::nPorts(PortType portType) const
{
	unsigned int result = 1;

	switch (portType) {
	case PortType::In:
		result = 1;
		break;

	case PortType::Out:
		result = 0;

	default:
		break;
	}

	return result;
}

NodeDataType OutputNode::dataType(PortType, PortIndex) const
{
	return NumberData().type();
}

std::shared_ptr<NodeData> OutputNode::outData(PortIndex)
{
	std::shared_ptr<NodeData> ptr;
	return ptr;
}

void OutputNode::setInData(std::shared_ptr<NodeData> data, PortIndex portIndex)
{
	_numberData = std::dynamic_pointer_cast<NumberData>(data);

	if (!_label)
		return;

	if (_numberData) {
		_label->setText(_numberData->numberAsText());
	}
	else {
		_label->clear();
	}

	_label->adjustSize();
}

QWidget* OutputNode::embeddedWidget()
{
	if (!_label) {
		_label = new QLabel();
		_label->setMargin(3);
	}

	return _label;
}

double OutputNode::number() const
{
	if (_numberData)
		return _numberData->number();

	return 0.0;
}
