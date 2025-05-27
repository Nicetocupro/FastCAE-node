#include<QWidget>
#include<QListWidgetItem>
#include<QPushButton>

// FileListTab.h - 添加拖拽数据角色
class FileListTab : public QWidget {
	Q_OBJECT
public:
	explicit FileListTab(QWidget* parent = nullptr);
	void loadFilesFromFolder(const QString& folderPath);

signals:
	void fileDropped(const QString& filePath); // 拖拽文件信号

private slots:
	void onFolderSelected();
	void onFileDoubleClicked(QListWidgetItem* item);
	void onStartDrag(Qt::DropAction action); // 拖拽开始

private:
	QListWidget* fileListView;
	QPushButton* selectFolderBtn;
};