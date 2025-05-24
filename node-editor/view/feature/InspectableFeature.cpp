#include "InspectableFeature.h"
#include <QtCore/QDebug>

#include "view/dialog/NodeInfoDialog.h"

InspectableFeature::InspectableFeature(BaseNodeDelegateModel* model)
    : NodeStateAccessorFeature(model)
{
    Q_ASSERT(_model != nullptr);
}

void InspectableFeature::showNodeInfoDialog(QWidget* parent)
{
    Q_ASSERT(_model); // Ensure model is valid
    qDebug() << _model->caption() << "double-clicked. Showing info dialog via InspectableFeature.";

    // Create and show the dialog, passing this feature instance
    NodeInfoDialog dialog(this, parent); // Pass 'this' (the feature) and parent
    dialog.exec(); // Show modally
}
