#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QToolButton>
#include <QVariant>

#include "viewmodel/node/BaseNodeDelegateModel.h"

class NodeDataEditWidget : public QWidget {
	Q_OBJECT

public:
	explicit NodeDataEditWidget(QWidget *parent = nullptr);

	void setNodeData(BaseNodeDelegateModel* model, QtNodes::PortType type, QtNodes::PortIndex index);

	QtNodes::PortType portType() const { return m_currentPortType; }
	QtNodes::PortIndex portIndex() const { return m_currentPortIndex; }

signals:
	void valueChanged();
	void closed();

private slots:
	void onEditButtonClicked();
	void onCloseButtonClicked();
	void onNodeDataUpdated(QtNodes::PortIndex index);

private:
	void refreshDisplay();
	void displayValueInLabel(const std::shared_ptr<QtNodes::NodeData>& data, const NodeDataType& dataType);
	void clear();

	BaseNodeDelegateModel* m_currentNodeModel;
	QtNodes::PortType m_currentPortType;
	QtNodes::PortIndex m_currentPortIndex;

	QLabel *m_dataNameLabel;
	QLabel *m_dataTypeLabel;
	QLabel *m_connectionCountLabel;
	QLabel *m_displayValueLabel;
	QPushButton *m_editButton;
	QToolButton *m_closeToolButton;
};
