#pragma once

#include <QMainWindow>
#include <QMenuBar.h>
#include <QAction.h>
#include <qmessagebox.h>
#include <qtoolbar.h>

class AllNodeList;
class QListWidgetItem;
class NodeInfo;
class NodeCanvas;
class CanvasModel;

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	MainWindow(CanvasModel* model, QWidget* parent = nullptr);
	~MainWindow();

protected:
	void resizeEvent(QResizeEvent* e);

private:
	void init_menu();
	void init_toolbar();
	void init_widget();
	void set_all_node_list();
	void set_use_node_list();

private:
	AllNodeList* m_all_node;
	NodeInfo* m_current_node;
	CanvasModel* m_model;
	NodeCanvas* m_canvas;
};
