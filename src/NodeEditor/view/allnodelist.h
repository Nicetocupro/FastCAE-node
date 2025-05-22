#pragma once

#include <qlistwidget.h>
#include <QtNodes/DataFlowGraphicsScene>

class NODE_EDITOR_PUBLIC AllNodeList : public QListWidget {
	Q_OBJECT

public:
	AllNodeList(QWidget* parent = nullptr);
	~AllNodeList();

signals:
	void add_item(QString& text, QString& model);

protected:
	// 声明支持的MIME类型
	QStringList mimeTypes() const override {
		return QStringList() << "application/x-nodeitem";
	}

	// 创建拖拽数据包
	QMimeData* mimeData(const QList<QListWidgetItem*> items) const override;

private:
	void addListItem(const QString& text, const QString& modelName);
};
