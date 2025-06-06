#pragma once

#include <QtNodes/NodeDelegateModel>

using QtNodes::NodeDelegateModel;
using QtNodes::PortType;
using QtNodes::NodeDataType;
using QtNodes::PortIndex;
using QtNodes::NodeData;

class QLineEdit;
class NumberData;

class InputNode : public NodeDelegateModel
{
	Q_OBJECT

public:
	InputNode();
	virtual ~InputNode() = default;

public:
	QString caption() const override { return QStringLiteral("数值输入"); }

	bool captionVisible() const override { return false; }

	QString name() const override { return "Resource"; }

public:
	QJsonObject save() const override;

	void load(QJsonObject const& p) override;

public:
	unsigned int nPorts(PortType portType) const override;

	NodeDataType dataType(PortType portType, PortIndex portIndex) const override;

	std::shared_ptr<NodeData> outData(PortIndex port) override;

	void setInData(std::shared_ptr<NodeData>, PortIndex) override {}

	QWidget* embeddedWidget() override;

public:
	void setNumber(double number);

private Q_SLOTS:

	void onTextEdited(QString const& string);

private:
	std::shared_ptr <NumberData> _number;

	QLineEdit* _lineEdit;
};
