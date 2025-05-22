#pragma once

#include <QObject>
#include <QtNodes/DataFlowGraphicsScene>

using QtNodes::DataFlowGraphicsScene;
using QtNodes::DataFlowGraphModel;
using QtNodes::NodeDelegateModelRegistry;

class NODE_EDITOR_PUBLIC CanvasModel : public QObject {
    Q_OBJECT

public:
    CanvasModel(QObject* parent = nullptr);
    ~CanvasModel() = default;

public:
    std::shared_ptr<NodeDelegateModelRegistry> registry;
    DataFlowGraphModel* dataFlowGraphModel;
    DataFlowGraphicsScene* scene;

    void addNode(const QPointF& pos, const QString& modelName);

private:
    void setupSignalConnections();
};
