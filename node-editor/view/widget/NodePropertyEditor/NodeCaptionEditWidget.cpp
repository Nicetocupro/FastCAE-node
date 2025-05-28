#include "NodeCaptionEditWidget.h"

#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QDebug>
#include <QSpacerItem>
#include <QIcon>
#include <QStyle> // Needed for style pixmap

NodeCaptionEditWidget::NodeCaptionEditWidget(QWidget *parent)
    : QWidget(parent), m_nodeStateAccessor(nullptr)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);

    // Header Layout with title and close button
    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *headerLabel = new QLabel(tr("<b>Node Caption Properties</b>"));
    headerLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    headerLayout->addWidget(headerLabel, 1);

    m_closeToolButton = new QToolButton(this);
    // Use standard pixmap for close icon for better platform integration
    QIcon closeIcon = QApplication::style()->standardIcon(QStyle::SP_TitleBarCloseButton);
    m_closeToolButton->setIcon(closeIcon);
    m_closeToolButton->setToolTip(tr("Close properties panel"));
    m_closeToolButton->setFixedSize(24, 24);
    m_closeToolButton->setAutoRaise(true); // RE-ENABLE autoRaise for the flat look

    // Apply QSS to ensure visibility and define hover/pressed states
    m_closeToolButton->setStyleSheet(
        "QToolButton { border: none; background-color: transparent; padding: 2px; }" // Default: transparent, no border
        "QToolButton:hover { background-color: #e81123; border-radius: 3px; }"     // Windows 10/11 red on hover
        "QToolButton:pressed { background-color: #f1707a; }"                       // Slightly lighter red on press
        "QToolButton:disabled { opacity: 0.5; }"                                   // Grey out when disabled
    );
    // Note: The icon itself might need to be white for a dark red background.
    // Standard icons typically adapt, but if not, you might need a custom icon.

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

void NodeCaptionEditWidget::setNodeModel(NodeStateAccessor* accessor) {
    m_nodeStateAccessor = accessor;
    refreshDisplay();
}

void NodeCaptionEditWidget::refreshDisplay() {
    if (m_nodeStateAccessor && m_nodeStateAccessor->getModel()) {
        QString currentCaption = m_nodeStateAccessor->getCaption();
        m_captionLineEdit->setText(currentCaption);
        m_captionLineEdit->setEnabled(true);
        m_closeToolButton->setEnabled(true);
    } else {
        clear();
    }
}

void NodeCaptionEditWidget::onCaptionEditingFinished() {
    if (m_nodeStateAccessor && m_nodeStateAccessor->getModel()) {
        QString newCaption = m_captionLineEdit->text().trimmed();
        if (newCaption != m_nodeStateAccessor->getCaption()) {
            if (newCaption.isEmpty()) {
                QMessageBox::warning(this, tr("Warning"), tr("Node caption cannot be empty."));
                m_captionLineEdit->setText(m_nodeStateAccessor->getCaption());
                return;
            }

            m_nodeStateAccessor->setCaption(newCaption);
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
    m_nodeStateAccessor = nullptr;
}

void NodeCaptionEditWidget::onCloseButtonClicked() {
    emit closed();
}
