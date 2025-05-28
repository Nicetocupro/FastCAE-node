#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QToolButton>

#include "view/feature/NodeStateAccessor.hpp"

class NodeCaptionEditWidget : public QWidget {
	Q_OBJECT

public:
	explicit NodeCaptionEditWidget(QWidget *parent = nullptr);

	// Sets the node model to be displayed/edited
	void setNodeModel(NodeStateAccessor* accessor);

	signals:
		// Emitted when the caption is successfully changed
		void captionEdited(const QString& newCaption);
	void closed(); // Signal emitted when close button is clicked

private slots:
	void onCaptionEditingFinished();
	void onCloseButtonClicked(); // Slot for the close button

private:
	void refreshDisplay();
	void clear(); // Helper to reset the widget state

	NodeStateAccessor* m_nodeStateAccessor;

	QLabel *m_captionLabel;
	QLineEdit *m_captionLineEdit;
	QToolButton *m_closeToolButton;
};
