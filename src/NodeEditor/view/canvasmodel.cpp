#include "canvasmodel.h"

#include "DataTypeRegistry.h"
#include "BaseNodeDelegateModel.h"
#include <QtNodes/DataFlowGraphModel>
#include <qevent.h>
#include <qmimedata.h>

#include "exampleNode1.hpp"
#include "exampleNode2.hpp"
#include "exampleNode3.hpp"
#include "exampleNode4.hpp"
#include "exampleNode5.hpp"
#include "exampleNode6.hpp"
#include "DraggableDataNodeModel.hpp"
#include "DroppableDataNodeModel.hpp"
#include "FileDroppableNodeModel.hpp"

// static std::shared_ptr<NodeDelegateModelRegistry> registerDataModels()
// {
//     auto ret = std::make_shared<NodeDelegateModelRegistry>();
//     ret->registerModel<InputNode>("Sources");
//     ret->registerModel<TextInputNode>("Sources");
//     ret->registerModel<OutputNode>("Displays");
//     ret->registerModel<OperationNode>("Operators");
//     
//     ret->registerModel<StaticImageDisplayModel>([]()
//     {
//         return std::make_unique<StaticImageDisplayModel>(":/MyNode/terminal.png");
//     }, "ImageNode");
//     
//     ret->registerModel<exampleNode1>("example");
//     ret->registerModel<exampleNode2>("example");
//     ret->registerModel<exampleNode3>("example");
//     ret->registerModel<exampleNode4>("example");
//     ret->registerModel<EditableNodeModel>("example");
//     ret->registerModel<exampleNode5>("example");
//     ret->registerModel<exampleNode6>("example");
//     
//     return ret;
// }

CanvasModel::CanvasModel(QObject *parent)
	: QObject(parent)
{
    dataFlowGraphModel = new DataFlowGraphModel(GlobalNodeModelRegistry::instance());
    scene = new DataFlowGraphicsScene(*dataFlowGraphModel, this);

    setupSignalConnections();

    // 确保场景有效
    Q_ASSERT(scene != nullptr);
    Q_ASSERT(dataFlowGraphModel != nullptr);    
}

void CanvasModel::addNode(const QPointF& pos, const QString& modelName)
{
    QtNodes::NodeId newId = dataFlowGraphModel->addNode(modelName);

    if (newId != QtNodes::InvalidNodeId) {
        // 设置位置
        dataFlowGraphModel->setNodeData(newId,
            QtNodes::NodeRole::Position,
            pos
        );
    }
}

void CanvasModel::setupSignalConnections()
{
    // 1. 连接 nodeClicked 信号
    connect(scene, &QtNodes::BasicGraphicsScene::nodeClicked,
            this, [this](QtNodes::NodeId nodeId)
            {
                BaseNodeDelegateModel* statefulModel = dataFlowGraphModel->delegateModel<BaseNodeDelegateModel>(nodeId);
                if (statefulModel)
                {
                    statefulModel->onNodeClicked();
                }
            });

    // 2. 连接 nodeDoubleClicked 信号
    connect(scene, &QtNodes::BasicGraphicsScene::nodeDoubleClicked,
            this, [this](QtNodes::NodeId nodeId)
            {
                BaseNodeDelegateModel* statefulModel = dataFlowGraphModel->delegateModel<BaseNodeDelegateModel>(nodeId);
                if (statefulModel)
                {
                    statefulModel->onNodeDoubleClicked();
                }
            });

    // 3. 连接 nodeHovered 信号
    connect(scene, &QtNodes::BasicGraphicsScene::nodeHovered,
            this, [this](QtNodes::NodeId nodeId, const QPoint& screenPos)
            {
                BaseNodeDelegateModel* statefulModel = dataFlowGraphModel->delegateModel<BaseNodeDelegateModel>(nodeId);
                if (statefulModel)
                {
                    statefulModel->onNodeHovered(screenPos);
                }
            });

    // 4. 连接 nodeHoverLeft 信号
    connect(scene, &QtNodes::BasicGraphicsScene::nodeHoverLeft,
            this, [this](QtNodes::NodeId nodeId)
            {
                BaseNodeDelegateModel* statefulModel = dataFlowGraphModel->delegateModel<BaseNodeDelegateModel>(nodeId);
                if (statefulModel)
                {
                    statefulModel->onNodeHoverLeft();
                }
            });

    // 5. 连接 nodeContextMenu 信号
    connect(scene, &QtNodes::BasicGraphicsScene::nodeContextMenu,
            this, [this](QtNodes::NodeId nodeId, const QPointF& screenPos)
            {
                BaseNodeDelegateModel* statefulModel = dataFlowGraphModel->delegateModel<BaseNodeDelegateModel>(nodeId);
                if (statefulModel)
                {
                    statefulModel->onNodeContextMenu(screenPos);
                }
            });
}
