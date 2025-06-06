#pragma once

#include <QtNodes/NodeData>

using QtNodes::NodeData;
using QtNodes::NodeDataType;

class TextData : public NodeData
{
public:
	TextData()
		: _text("")
	{}

	TextData(QString const text)
		: _text(text)
	{}

	NodeDataType type() const override { return NodeDataType{ "text", QStringLiteral("文本") }; }

	QString text() const { return _text; }

private:
	QString _text;
};
