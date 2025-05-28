#include "mainwindow.h"

#include "allnodelist.h"
#include "nodeinfo.h"
#include "nodecanvas.h"
#include "canvasmodel.h"

#include <qsplitter.h>
#include <qlayout.h>
#include <qinputdialog.h>
#include <qtabwidget.h>

#include "NodePropertyEditor/NodePropertyEditor.h"

MainWindow::MainWindow(CanvasModel* model, QWidget* parent)
	: QMainWindow(parent)
	, m_model(model)
{
	init_menu();
	init_toolbar();
	init_widget();
}

MainWindow::~MainWindow()
{}

void MainWindow::resizeEvent(QResizeEvent* e)
{
	QSplitter* splitter = this->findChild<QSplitter*>();
	if (splitter) {
		int center = splitter->size().width() - 480;
		splitter->setStretchFactor(1, 1);
		splitter->setSizes({ 240, center, 240 });
	}
}

void MainWindow::init_menu()
{
	auto menu_bar = menuBar();

	auto file_menu = menu_bar->addMenu(QStringLiteral("文件(&F)"));
	auto new_action = new QAction(QStringLiteral("新建(&N)"));
	auto open_action = new QAction(QStringLiteral("打开(&O)"));
	auto save_action = new QAction(QStringLiteral("保存(&S)"));
	auto save_as_action = new QAction(QStringLiteral("另存为"));
	auto exit_action = new QAction(QStringLiteral("退出"));
	file_menu->addAction(new_action);
	file_menu->addAction(open_action);
	file_menu->addSeparator();
	file_menu->addAction(save_action);
	file_menu->addAction(save_as_action);
	file_menu->addSeparator();
	file_menu->addAction(exit_action);

	connect(new_action, &QAction::triggered, [=]() {
		auto state = QMessageBox::question(this, QStringLiteral("重要提示"), QStringLiteral("退出当前编辑，是否继续？"));
		if (state == QMessageBox::Yes) {
			QMessageBox::warning(this, QStringLiteral("提示"), QStringLiteral("点击了是"));
		}
		else {
			QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("点击了否"));
		}
		});
}

void MainWindow::init_toolbar()
{
	auto toolbar = new QToolBar("toolbar");
	toolbar->setFloatable(false);
	toolbar->setMovable(false);
	addToolBar(toolbar);
	auto add_node_action = new QAction();
	add_node_action->setToolTip(QStringLiteral("测试改变节点信息"));
	add_node_action->setIcon(QIcon(":/MyNode/line.png"));
	toolbar->addAction(add_node_action);
	connect(add_node_action, &QAction::triggered, [=]() {
		QJsonArray input;
		for (int i = 0; i < 3; i++)
		{
			QJsonObject obj;
			obj.insert("name", QStringLiteral("端口") + QString::number(i + 10));
			input.append(obj);
		}
		QJsonArray output;
		for (int i = 0; i < 3; i++)
		{
			QJsonObject obj;
			obj.insert("name", QStringLiteral("端口") + QString::number(i + 30));
			output.append(obj);
		}
		Q_EMIT m_current_node->nodeUpdate(QStringLiteral("新节点"), input, output);
		});
}

void MainWindow::init_widget()
{
	auto central_widget = new QWidget;

	auto tab_widget = new QTabWidget;
	tab_widget->setTabPosition(QTabWidget::North);
	m_all_node = new AllNodeList();
	QString s1 = QStringLiteral("输入节点");
	QString s2 = "Resource";
	Q_EMIT m_all_node->add_item(s1, s2);
	s1 = QStringLiteral("文本输入节点");
	s2 = "TextResource";
	Q_EMIT m_all_node->add_item(s1, s2);
	s1 = QStringLiteral("输出节点");
	s2 = "Display";
	Q_EMIT m_all_node->add_item(s1, s2);
	s1 = QStringLiteral("运算节点");
	s2 = "Operation";
	Q_EMIT m_all_node->add_item(s1, s2);
	tab_widget->addTab(m_all_node, QStringLiteral("模板"));
	tab_widget->addTab(new QWidget, QStringLiteral("使用"));

	m_canvas = new NodeCanvas(m_model);
	m_current_node = new NodeInfo;

	auto m_splitter = new QSplitter();
	m_splitter->addWidget(tab_widget);
	m_splitter->addWidget(m_canvas);
	// m_splitter->addWidget(m_current_node);

	auto layout = new QVBoxLayout;
	layout->addWidget(m_splitter);

	central_widget->setLayout(layout);
	setCentralWidget(central_widget);


	NodePropertyEditor *m_propertyEditor;
	m_propertyEditor = new NodePropertyEditor(this);
	addDockWidget(Qt::RightDockWidgetArea, m_propertyEditor); // 停靠在右侧
}
