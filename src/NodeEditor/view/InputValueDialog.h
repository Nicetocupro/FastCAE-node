#pragma once

#include <QDialog>
#include <QString>

QT_BEGIN_NAMESPACE
class QTextEdit;
class QPushButton;
QT_END_NAMESPACE

/**
 * @brief A simple dialog for entering multiline text or loading text from a file.
 */
class InputValueDialog : public QDialog
{
    Q_OBJECT

public:
    // Constructor takes the initial text and parent widget.
    explicit InputValueDialog(const QString &initialText = QString(), QWidget *parent = nullptr);

    // Returns the text currently in the text edit.
    QString getTextValue() const;

private slots:
    // Slot to handle the "Load from File..." button click.
    void loadFromFile();

private:
    QTextEdit* _textEdit;
    QPushButton* _loadButton;
    QPushButton* _okButton;
    QPushButton* _cancelButton;
};
