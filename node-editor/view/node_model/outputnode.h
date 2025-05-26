#pragma once

#include <QtNodes/NodeDelegateModel>

using QtNodes::NodeData;
using QtNodes::NodeDataType;
using QtNodes::NodeDelegateModel;
using QtNodes::PortIndex;
using QtNodes::PortType;

class NumberData;
class QLabel;

class OutputNode : public NodeDelegateModel
{
	Q_OBJECT

public:
	OutputNode();
	~OutputNode() = default;

public:
	QString caption() const override { return QStringLiteral("数值输出"); }

	bool captionVisible() const override { return true; }

	QString name() const override { return "Display"; }

public:
	unsigned int nPorts(PortType portType) const override;

	NodeDataType dataType(PortType portType, PortIndex portIndex) const override;

	std::shared_ptr<NodeData> outData(PortIndex port) override;

	void setInData(std::shared_ptr<NodeData> data, PortIndex portIndex) override;

	QWidget* embeddedWidget() override;

	double number() const;

private:
	std::shared_ptr<NumberData> _numberData;

	QLabel* _label;
};
