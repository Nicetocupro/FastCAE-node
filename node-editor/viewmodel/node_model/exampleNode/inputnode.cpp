#include "inputnode.h"

#include <qlineedit.h>
#include <qvalidator.h>
#include <qjsonvalue.h>

#include "../numberdata.h"

InputNode::InputNode()
	: _lineEdit{ nullptr }
	, _number(std::make_shared<NumberData>(0.0))
{}

QJsonObject InputNode::save() const
{
	QJsonObject modelJson = NodeDelegateModel::save();

	modelJson["number"] = QString::number(_number->number());

	return modelJson;
}

void InputNode::load(QJsonObject const& p)
{
	QJsonValue v = p["number"];

	if (!v.isUndefined()) {
		QString strNum = v.toString();

		bool ok;
		double d = strNum.toDouble(&ok);
		if (ok) {
			_number = std::make_shared<NumberData>(d);

			if (_lineEdit)
				_lineEdit->setText(strNum);
		}
	}
}

unsigned int InputNode::nPorts(PortType portType) const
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

void InputNode::onTextEdited(QString const& str)
{
	bool ok = false;

	double number = str.toDouble(&ok);

	if (ok) {
		_number = std::make_shared<NumberData>(number);

		Q_EMIT dataUpdated(0);

	}
	else {
		Q_EMIT dataInvalidated(0);
	}
}

NodeDataType InputNode::dataType(PortType, PortIndex) const
{
	return NumberData().type();
}

std::shared_ptr<NodeData> InputNode::outData(PortIndex)
{
	return _number;
}

QWidget* InputNode::embeddedWidget()
{
	if (!_lineEdit) {
		_lineEdit = new QLineEdit();

		_lineEdit->setValidator(new QDoubleValidator());
		_lineEdit->setMaximumSize(_lineEdit->sizeHint());

		connect(_lineEdit, &QLineEdit::textChanged, this, &InputNode::onTextEdited);

		_lineEdit->setText(QString::number(_number->number()));
	}

	return _lineEdit;
}

void InputNode::setNumber(double n)
{
	_number = std::make_shared<NumberData>(n);

	Q_EMIT dataUpdated(0);

	if (_lineEdit)
		_lineEdit->setText(QString::number(_number->number()));
}
