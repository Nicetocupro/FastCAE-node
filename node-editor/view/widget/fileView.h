#pragma once

#include "fileListView.h"
#include <QWidget>
#include <memory>

namespace ModelView {
	class ViewModel;
	class ViewModelDelegate;
} // namespace ModelView

class FileModel;
class FileListView;
class QPushButton;

class FileView : public QWidget {
	Q_OBJECT

public:
	explicit FileView(QWidget* parent = nullptr);
	virtual ~FileView() override;

private slots:
	void onFolderSelected();

private:
	FileListView* m_view{ nullptr };
	QPushButton*  m_selectFolderBtn{ nullptr };

	FileModel*	  m_model{ nullptr }; // 保持为裸指针，但 FileView 不负责删除
	std::unique_ptr<ModelView::ViewModel>		  m_viewModel;
	std::unique_ptr<ModelView::ViewModelDelegate> m_delegate;
};