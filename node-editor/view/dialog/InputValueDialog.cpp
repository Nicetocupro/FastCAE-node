#include "InputValueDialog.h"

#include <QtWidgets>

InputValueDialog::InputValueDialog(const QString &initialText, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Set Input Value")); // 设置窗口标题 "设置输入值"

    _textEdit = new QTextEdit(initialText);
    _textEdit->setAcceptRichText(false); // Usually we want plain text
    _textEdit->setMinimumHeight(150); // Provide a reasonable minimum size

    _loadButton = new QPushButton(tr("Load from File...")); // “从文件加载...”
    _okButton = new QPushButton(tr("OK"));
    _cancelButton = new QPushButton(tr("Cancel")); // “取消”

    // --- 布局 ---
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(_textEdit);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(_loadButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(_okButton);
    buttonLayout->addWidget(_cancelButton);

    mainLayout->addLayout(buttonLayout);

    // --- 连接 ---
    connect(_loadButton, &QPushButton::clicked, this, &InputValueDialog::loadFromFile);
    connect(_okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(_cancelButton, &QPushButton::clicked, this, &QDialog::reject);

    resize(400, 300); // Set a default size
}

QString InputValueDialog::getTextValue() const
{
    return _textEdit->toPlainText(); // Return plain text
}

void InputValueDialog::loadFromFile()
{
    QString filePath = QFileDialog::getOpenFileName(this,
                                                    tr("Open Text File"), // “打开文本文件”
                                                    QString(), // Default directory
                                                    tr("Text Files (*.txt);;All Files (*)")); // 文件过滤器

    if (!filePath.isEmpty()) {
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            _textEdit->setPlainText(in.readAll()); // Read entire file into text edit
            file.close();
        } else {
            QMessageBox::warning(this, tr("Error"), tr("Could not open file: %1").arg(file.errorString()));
        }
    }
}

