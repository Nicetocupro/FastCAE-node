#include "fileView.h"
#include "fileListView.h"
#include "model/fileModel.h"

#include "mvvm/viewmodel/viewmodeldelegate.h"
#include "mvvm/viewmodel/defaultviewmodel.h"

#include <qboxlayout.h>
#include <qpushbutton.h>
#include <qfiledialog.h>

FileView::FileView(QWidget* parent)
	: QWidget(parent)
	, m_view(new FileListView(this))
	, m_selectFolderBtn(new QPushButton("Select Folder", this))
	, m_model(new FileModel())											  // 创建模型
	, m_viewModel(std::make_unique<ModelView::DefaultViewModel>(m_model)) // ViewModel 接管所有权
	, m_delegate(std::make_unique<ModelView::ViewModelDelegate>())
{
	auto layout = new QVBoxLayout(this);
	layout->addWidget(m_selectFolderBtn);
	layout->addWidget(m_view);
	setLayout(layout);

	// 连接 MVVM 组件
	m_view->setModel(m_viewModel.get());
	m_view->setItemDelegate(m_delegate.get());

	connect(m_selectFolderBtn, &QPushButton::clicked, this, &FileView::onFolderSelected);
}

FileView::~FileView()
{
}

void FileView::onFolderSelected()
{
	QString folder = QFileDialog::getExistingDirectory(this, "Select Folder");
	if(!folder.isEmpty()) {
		// 视图通知模型加载数据
		m_model->loadFromFolder(folder);
	}
}