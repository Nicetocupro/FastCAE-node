#pragma once

#include <QtNodes/NodeDelegateModel>
#include <QtNodes/internal/NodeGraphicsObject.hpp>

#include <QtCore/QJsonObject>
#include <QtCore/QObject>
#include <QtWidgets/QLabel>

#include <iostream>

class NumberData;


using QtNodes::NodeData;
using QtNodes::NodeDataType;
using QtNodes::NodeDelegateModel;
using QtNodes::PortIndex;
using QtNodes::PortType;

class OperationNode : public NodeDelegateModel
{
	Q_OBJECT

public:
	OperationNode();
	~OperationNode() = default;

public:
	QString caption() const override { return QStringLiteral("数值运算"); }

	QString name() const override { return QStringLiteral("Operation"); }

public Q_SLOT:
	void setType(int);

public:
	unsigned int nPorts(PortType portType) const override;

	NodeDataType dataType(PortType portType, PortIndex portIndex) const override;

	std::shared_ptr<NodeData> outData(PortIndex port) override;

	void setInData(std::shared_ptr<NodeData> data, PortIndex portIndex) override;

	QWidget* embeddedWidget() override { return nullptr; }

private:
	void compute(int index);

protected:
	std::weak_ptr<NumberData> _number1;
	std::weak_ptr<NumberData> _number2;

	std::shared_ptr<NumberData> _result;

private:
	int m_compute_type;
};
