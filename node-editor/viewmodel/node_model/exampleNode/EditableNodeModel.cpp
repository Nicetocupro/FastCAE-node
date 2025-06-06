#include "EditableNodeModel.h"
#include "viewmodel/registry/DataTypeRegistry.h"

#include <QDebug>

EditableNodeModel::EditableNodeModel()
    : DynamicPortsNodeModel(),
      EditableFeature(this)
{
}

QString EditableNodeModel::caption() const
{
    return QStringLiteral("Editable Node");
}

void EditableNodeModel::processInputs()
{
}

/**
 * @brief Called when the node's graphical representation is double-clicked.
 * This implementation delegates to the EditableFeature to show the port editor dialog.
 */
void EditableNodeModel::onNodeDoubleClicked()
{
    qDebug() << caption() << "double-clicked. Delegating to EditableFeature.";
    // Call the method from EditableFeature.
    // 'this' is an EditableNodeModel, which IS AN EditableFeature.
    // The optional parent widget can be passed if available, e.g., from the view.
    showPortEditorDialog();
}
