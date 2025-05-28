#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QToolButton>
#include <QVariant>

#include "view/feature/NodeStateAccessor.hpp"
#include "view/node/BaseNodeDelegateModel.h"
#include "view/dialog/InputValueDialog.h"

class NodeDataEditWidget : public QWidget {
	Q_OBJECT

public:
	// Renamed constructor
	explicit NodeDataEditWidget(QWidget *parent = nullptr);

	// Sets the node data source (formerly "port") to be displayed/edited
	void setNodeData(NodeStateAccessor* accessor, QtNodes::PortType type, QtNodes::PortIndex index);

	QtNodes::PortType portType() const { return m_currentPortType; }
	QtNodes::PortIndex portIndex() const { return m_currentPortIndex; }

	signals:
		// Emitted when an input data's value is successfully changed
		void valueChanged();
	void closed(); // Signal emitted when close button is clicked

private slots:
	void onEditButtonClicked(); // Slot for the "Edit" button
	void onCloseButtonClicked(); // Slot for the close button

private:
	void refreshDisplay();
	// Helper for label display, now more general for NodeData
	void displayValueInLabel(const std::shared_ptr<QtNodes::NodeData>& data, const NodeDataType& dataType);
	void clear(); // Helper to reset the widget state

	NodeStateAccessor* m_nodeStateAccessor;
	QtNodes::PortType m_currentPortType;
	QtNodes::PortIndex m_currentPortIndex;

	QLabel *m_dataNameLabel;
	QLabel *m_dataTypeLabel;
	QLabel *m_connectionCountLabel;
	QLabel *m_displayValueLabel; // Label to display current value
	QPushButton *m_editButton;   // Button to trigger editing
	QToolButton *m_closeToolButton; // Close button
};
