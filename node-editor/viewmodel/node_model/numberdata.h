#pragma once

#include <QtNodes/NodeData>

using QtNodes::NodeData;
using QtNodes::NodeDataType;

class NumberData : public NodeData
{
public:
	NumberData()
		: _number(0.0)
	{}

	NumberData(double const number)
		: _number(number)
	{}

	NodeDataType type() const override { return NodeDataType{ "number", QStringLiteral("") }; }

	double number() const { return _number; }

	QString numberAsText() const { return QString::number(_number, 'f'); }

private:
	double _number;
};
