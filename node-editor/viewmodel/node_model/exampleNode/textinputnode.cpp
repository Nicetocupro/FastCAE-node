#include "textinputnode.h"

#include <qlineedit.h>
#include <qvalidator.h>
#include <qjsonvalue.h>

#include "../TextData.h"

TextInputNode::TextInputNode()
	: _lineEdit{ nullptr }
	, _text(std::make_shared<TextData>())
{}

QJsonObject TextInputNode::save() const
{
	QJsonObject modelJson = NodeDelegateModel::save();

	modelJson["text"] = _text->text();

	return modelJson;
}

void TextInputNode::load(QJsonObject const& p)
{
	QJsonValue v = p["text"];

	if (!v.isUndefined()) {
		QString strNum = v.toString();

		_text = std::make_shared<TextData>(strNum);

		if (_lineEdit)
			_lineEdit->setText(strNum);
	}
}

unsigned int TextInputNode::nPorts(PortType portType) const
{
	unsigned int result = 1;

	switch (portType) {
	case PortType::In:
		result = 0;
		break;

	case PortType::Out:
		result = 1;

	default:
		break;
	}

	return result;
}

void TextInputNode::onTextEdited(QString const& str)
{
	_text = std::make_shared<TextData>(str);

	Q_EMIT dataUpdated(0);
}

NodeDataType TextInputNode::dataType(PortType, PortIndex) const
{
	return TextData().type();
}

std::shared_ptr<NodeData> TextInputNode::outData(PortIndex)
{
	return _text;
}

QWidget* TextInputNode::embeddedWidget()
{
	if (!_lineEdit) {
		_lineEdit = new QLineEdit();

		_lineEdit->setValidator(new QDoubleValidator());
		_lineEdit->setMaximumSize(_lineEdit->sizeHint());

		connect(_lineEdit, &QLineEdit::textChanged, this, &TextInputNode::onTextEdited);

		_lineEdit->setText(_text->text());
	}

	return _lineEdit;
}

void TextInputNode::setText(QString t)
{
	_text = std::make_shared<TextData>(t);

	Q_EMIT dataUpdated(0);

	if (_lineEdit)
		_lineEdit->setText(_text->text());
}
