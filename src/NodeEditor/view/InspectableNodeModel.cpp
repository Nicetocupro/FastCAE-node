#include "InspectableNodeModel.h"
#include <QtCore/QDebug>

#include "InspectableFeature.h"

InspectableNodeModel::InspectableNodeModel(std::shared_ptr<DataTypeRegistry> registry)
    : BaseNodeDelegateModel(), InspectableFeature(this, registry)
{
}

void InspectableNodeModel::onNodeDoubleClicked()
{
    // Here, you might want to pass a relevant parent widget if available
    // For example, if the node has access to its QGraphicsObject which has a view:
    // QWidget* viewParent = (this->graphicsObject() && this->graphicsObject()->scene()) ?
    //                       this->graphicsObject()->scene()->views().first() : nullptr;
    // _inspectableFeature->showNodeInfoDialog(viewParent);
    showNodeInfoDialog(); // Passing nullptr for simplicity here
}