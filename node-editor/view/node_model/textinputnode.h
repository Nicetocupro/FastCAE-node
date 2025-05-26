#pragma once

#include <QtNodes/NodeDelegateModel>

using QtNodes::NodeDelegateModel;
using QtNodes::PortType;
using QtNodes::NodeDataType;
using QtNodes::PortIndex;
using QtNodes::NodeData;

class QLineEdit;
class TextData;

class TextInputNode : public NodeDelegateModel
{
	Q_OBJECT

public:
	TextInputNode();
	virtual ~TextInputNode() = default;

public:
	QString caption() const override { return QStringLiteral("文本输入"); }

	bool captionVisible() const override { return false; }

	QString name() const override { return "TextResource"; }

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
	void setText(QString text);

private Q_SLOTS:

	void onTextEdited(QString const& string);

private:
	std::shared_ptr <TextData> _text;

	QLineEdit* _lineEdit;
};
