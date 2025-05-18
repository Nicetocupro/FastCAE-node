#include "canvasmodel.h"

#include <QtNodes/DataFlowGraphModel>

#include "inputnode.h"
#include "outputnode.h"
#include "operationnode.h"
#include "textinputnode.h"

#include <qevent.h>
#include <qmimedata.h>
#include <qlistwidget.h>

#include "DataTypeRegistry.hpp"
#include "BaseNodeDelegateModel.h"
#include "EditableNodeModel.h"
#include "exampleNode1.hpp"
#include "exampleNode2.hpp"
#include "exampleNode3.hpp"
#include "exampleNode4.hpp"
#include "StaticImageDisplayModel.hpp"
#include "FloatData.hpp"
#include "IntData.hpp"
#include "StringData.hpp"
#include "inputnode.h"
#include "outputnode.h"
#include "operationnode.h"

static std::shared_ptr<NodeDelegateModelRegistry> registerDataModels()
{
    auto ret = std::make_shared<NodeDelegateModelRegistry>();
    ret->registerModel<InputNode>("Sources");
    ret->registerModel<TextInputNode>("Sources");
    ret->registerModel<OutputNode>("Displays");
    ret->registerModel<OperationNode>("Operators");
    
    ret->registerModel<StaticImageDisplayModel>([]()
    {
        return std::make_unique<StaticImageDisplayModel>(":/MyNode/terminal.png");
    }, "ImageNode");
    
    auto dataTypeRegistry = std::make_shared<DataTypeRegistry>();

    // Register your data types here
    dataTypeRegistry->registerType(IntData::Type, []() { return std::make_shared<IntData>(); });
    dataTypeRegistry->registerType(FloatData::Type, []() { return std::make_shared<FloatData>(); });
    dataTypeRegistry->registerType(StringData::Type, []() { return std::make_shared<StringData>(); });

    ret->registerModel<exampleNode1>("example");
    ret->registerModel<exampleNode2>("example");
    ret->registerModel<exampleNode3>("example");

    ret->registerModel<exampleNode4>([dataTypeRegistry]()
    {
        return std::make_unique<exampleNode4>(dataTypeRegistry);
    }, "example");

    ret->registerModel<EditableNodeModel>([dataTypeRegistry]()
    {
        return std::make_unique<EditableNodeModel>(dataTypeRegistry);
    }, "example");
    
    return ret;
}

CanvasModel::CanvasModel(QObject *parent)
	: QObject(parent)
{
    std::shared_ptr<NodeDelegateModelRegistry> registry = registerDataModels();
    dataFlowGraphModel = new DataFlowGraphModel(registry);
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
