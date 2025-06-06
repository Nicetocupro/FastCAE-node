#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QToolButton>

#include "viewmodel/node/BaseNodeDelegateModel.h"

class NodeCaptionEditWidget : public QWidget {
	Q_OBJECT

public:
	explicit NodeCaptionEditWidget(QWidget *parent = nullptr);

	void setNodeModel(BaseNodeDelegateModel* model);

signals:
	void captionEdited(const QString& newCaption);
	void closed();

private slots:
	void onCaptionEditingFinished();
	void onCloseButtonClicked();

private:
	void refreshDisplay();
	void clear();

	BaseNodeDelegateModel* m_currentNodeModel;

	QLabel *m_captionLabel;
	QLineEdit *m_captionLineEdit;
	QToolButton *m_closeToolButton;
};
