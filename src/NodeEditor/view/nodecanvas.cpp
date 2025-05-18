#include "nodecanvas.h"

#include <qevent.h>
#include <qmimedata.h>
#include <qlistwidget.h>

NodeCanvas::NodeCanvas(CanvasModel* model, QWidget* parent)
	: GraphicsView(model->scene, parent)
	, m_model(model)
{
	setAcceptDrops(true);
	setRenderHint(QPainter::Antialiasing);
	setDragMode(QGraphicsView::RubberBandDrag);
	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
	setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);

	// 启用缩放控制
	setTransformationAnchor(GraphicsView::AnchorUnderMouse);
	setResizeAnchor(GraphicsView::AnchorUnderMouse);

	connect(model->scene, &QtNodes::BasicGraphicsScene::nodeDoubleClicked, [=](QtNodes::NodeId nodeId) {
		auto v = model->scene->nodeGraphicsObject(nodeId);
		auto s1 = model->dataFlowGraphModel->nodeData(nodeId, QtNodes::NodeRole::Type);
		auto s4 = s1.toString();
		qDebug() << s4;
		});

	connect(model->scene, &QtNodes::BasicGraphicsScene::nodeContextMenu, [=](QtNodes::NodeId nodeId, QPointF pos) {
		// 下方右键存在时无法调起，估计是因为view层居于scene层上方
		// 放弃画布右键
		// 重新按层级继承QtNodes::NodeGraphicsObject
		auto menu = new QMenu(this);
		auto add_input_port_action = menu->addAction(QStringLiteral("添加输入端口"));
		auto add_output_port_action = menu->addAction(QStringLiteral("添加输出端口"));
		menu->move(mapToGlobal(mapFromScene(pos)));
		menu->exec();
		});
}

void NodeCanvas::dragMoveEvent(QDragMoveEvent* event) {
	event->accept();
}

void NodeCanvas::dropEvent(QDropEvent* event)
{
	if (event->mimeData()->hasFormat("application/x-nodeitem")) {
		QByteArray data = event->mimeData()->data("application/x-nodeitem");
		QDataStream stream(&data, QIODevice::ReadOnly);
		QString modelType;
		stream >> modelType;

		// 创建节点
		QPointF scenePos = mapToScene(event->pos());
		if (m_model) {
			m_model->addNode(scenePos, modelType);
		}		
		event->acceptProposedAction();
	}
}

//void NodeCanvas::contextMenuEvent(QContextMenuEvent* event)
//{
//	auto menu = new QMenu(this);
//
//	auto add_input_port_action = menu->addAction(QStringLiteral("添加输入端口"));
//	auto add_output_port_action = menu->addAction(QStringLiteral("添加输出端口"));
//	auto operate_menu = menu->addMenu(QStringLiteral("切换运算逻辑"));
//	auto operate_action_1 = operate_menu->addAction(QStringLiteral("加法运算"));
//	auto operate_action_2 = operate_menu->addAction(QStringLiteral("减法运算"));
//	auto operate_action_3 = operate_menu->addAction(QStringLiteral("乘法运算"));
//	auto operate_action_4 = operate_menu->addAction(QStringLiteral("除法运算"));
//	menu->addSeparator();
//
//	connect(operate_action_1, &QAction::triggered, [=]() {
//		});
//	connect(operate_action_2, &QAction::triggered, [=]() {
//		});
//	connect(operate_action_3, &QAction::triggered, [=]() {
//		});
//	connect(operate_action_4, &QAction::triggered, [=]() {
//		});
//
//	auto data_menu = menu->addMenu(QStringLiteral("数据类型"));
//	auto data_action_1 = data_menu->addAction(QStringLiteral("文本"));
//	auto data_action_2 = data_menu->addAction(QStringLiteral("数值"));
//	auto data_action_3 = data_menu->addAction(QStringLiteral("文件"));
//
//	menu->exec(event->globalPos());
//}