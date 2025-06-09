#pragma once

#include <QObject>
#include <QtNodes/DataFlowGraphicsScene>
#include "NodePropertyEditor/NodePropertyEditor.h"

using QtNodes::DataFlowGraphicsScene;
using QtNodes::DataFlowGraphModel;
using QtNodes::NodeDelegateModelRegistry;

class CanvasModel : public QObject
{
    Q_OBJECT

public:
	CanvasModel(QObject* parent = nullptr, NodePropertyEditor* propertyEditor = nullptr);
    ~CanvasModel() = default;

public:
    std::shared_ptr<NodeDelegateModelRegistry> registry;
    DataFlowGraphModel* dataFlowGraphModel;
    DataFlowGraphicsScene* scene;

    void addNode(const QPointF& pos, const QString& modelName);
	std::shared_ptr<NodeDelegateModelRegistry> getInstance();
    
	void save();
	void load();

private:
	void setupSignalConnections();

private slots:
	void invokeNodeCreation(NodeId nodeId);
	void showNodeProperties(BaseNodeDelegateModel* model);

private:
	NodePropertyEditor* _propertyEditor;
};
