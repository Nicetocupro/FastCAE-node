#include "NodeCaptionEditWidget.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QDebug>
#include <QSpacerItem>
#include <QIcon>
#include <QStyle>

#include "view/feature/NodeStateAccessor.hpp"

NodeCaptionEditWidget::NodeCaptionEditWidget(QWidget *parent)
    : QWidget(parent), m_currentNodeModel(nullptr)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);

    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *headerLabel = new QLabel(tr("<b>Node Caption Properties</b>"));
    headerLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    headerLayout->addWidget(headerLabel, 1);

    m_closeToolButton = new QToolButton(this);
    QIcon closeIcon = QApplication::style()->standardIcon(QStyle::SP_TitleBarCloseButton);
    m_closeToolButton->setIcon(closeIcon);
    m_closeToolButton->setToolTip(tr("Close properties panel"));
    m_closeToolButton->setFixedSize(24, 24);
    m_closeToolButton->setAutoRaise(true);

    // m_closeToolButton->setStyleSheet(
    //     "QToolButton { border: none; background-color: transparent; padding: 2px; }"
    //     "QToolButton:hover { background-color: #e81123; border-radius: 3px; }"
    //     "QToolButton:pressed { background-color: #f1707a; }"
    //     "QToolButton:disabled { opacity: 0.5; }"
    // );

    connect(m_closeToolButton, &QToolButton::clicked, this, &NodeCaptionEditWidget::onCloseButtonClicked);
    headerLayout->addWidget(m_closeToolButton);

    mainLayout->addLayout(headerLayout);

    QFormLayout *formLayout = new QFormLayout();
    m_captionLabel = new QLabel(tr("Current Caption:"));
    m_captionLineEdit = new QLineEdit();
    connect(m_captionLineEdit, &QLineEdit::editingFinished, this, &NodeCaptionEditWidget::onCaptionEditingFinished);

    formLayout->addRow(m_captionLabel, m_captionLineEdit);

    mainLayout->addLayout(formLayout);

    mainLayout->addStretch();

    clear();
}

void NodeCaptionEditWidget::setNodeModel(BaseNodeDelegateModel* model) {
    m_currentNodeModel = model;
    refreshDisplay();
}

void NodeCaptionEditWidget::refreshDisplay() {
    if (m_currentNodeModel) {
        NodeStateAccessor tempAccessor(m_currentNodeModel);
        QString currentCaption = tempAccessor.getCaption();
        m_captionLineEdit->setText(currentCaption);
        m_captionLineEdit->setEnabled(true);
        m_closeToolButton->setEnabled(true);
    } else {
        clear();
    }
}

void NodeCaptionEditWidget::onCaptionEditingFinished() {
    if (m_currentNodeModel) {
        NodeStateAccessor tempAccessor(m_currentNodeModel);
        QString newCaption = m_captionLineEdit->text().trimmed();
        if (newCaption != tempAccessor.getCaption()) {
            if (newCaption.isEmpty()) {
                QMessageBox::warning(this, tr("Warning"), tr("Node caption cannot be empty."));
                m_captionLineEdit->setText(tempAccessor.getCaption());
                return;
            }

            tempAccessor.setCaption(newCaption);
            qDebug() << "NodeCaptionEditWidget: Node caption updated to:" << newCaption;
            emit captionEdited(newCaption);
        }
    }
}

void NodeCaptionEditWidget::clear() {
    m_captionLineEdit->clear();
    m_captionLineEdit->setPlaceholderText(tr("No node selected"));
    m_captionLineEdit->setEnabled(false);
    m_closeToolButton->setEnabled(false);
    m_currentNodeModel = nullptr;
}

void NodeCaptionEditWidget::onCloseButtonClicked() {
    emit closed();
}
