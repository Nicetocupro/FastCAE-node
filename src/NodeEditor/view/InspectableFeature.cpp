#include "InspectableFeature.h"
#include <QtCore/QDebug>

#include "NodeInfoDialog.h"

InspectableFeature::InspectableFeature(BaseNodeDelegateModel* model, std::shared_ptr<DataTypeRegistry> registry)
    : NodeStateAccessorFeature(model), _registry(std::move(registry))
{
    Q_ASSERT(_model != nullptr);
    Q_ASSERT(_registry != nullptr);
}

void InspectableFeature::showNodeInfoDialog(QWidget* parent)
{
    Q_ASSERT(_model); // Ensure model is valid
    qDebug() << _model->caption() << "double-clicked. Showing info dialog via InspectableFeature.";

    // Create and show the dialog, passing this feature instance
    NodeInfoDialog dialog(this, parent); // Pass 'this' (the feature) and parent
    dialog.exec(); // Show modally
}
