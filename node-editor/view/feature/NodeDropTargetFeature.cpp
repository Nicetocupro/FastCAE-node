#include "NodeDropTargetFeature.h"
#include <QDebug>

// --- _DropLabel Implementation ---
NodeDropTargetFeature::_DropLabel::_DropLabel(NodeDropTargetFeature* feature, QWidget* parent)
    : QLabel(parent), _feature(feature)
{
    setAcceptDrops(true);
    setAlignment(Qt::AlignCenter);
    setMinimumSize(100, 50);
    setText("");
    setStyleSheet("background-color: transparent; border: none;");
    _originalStyleSheet = styleSheet(); // Save original style
}

void NodeDropTargetFeature::_DropLabel::dragEnterEvent(QDragEnterEvent* event)
{
    qDebug() << "NodeDropTargetFeature::_DropLabel: DragEnter event";
    if (_feature && _feature->canAcceptDrag(event->mimeData()))
    {
        event->acceptProposedAction();
        setStyleSheet("background-color: #888; font-weight: bold; color: #ccc;");
        setText("Drop Here");
        qDebug() << "  Drag Accepted by Feature.";
    }
    else
    {
        event->ignore();
        setStyleSheet("background-color: #ffe0e0; font-weight: bold; color: red;");
        setText("Cannot Drop");
        qDebug() << "  Drag Rejected by Feature.";
    }
}

void NodeDropTargetFeature::_DropLabel::dragMoveEvent(QDragMoveEvent* event)
{
    qDebug() << "NodeDropTargetFeature::_DropLabel: DragMove event";
    if (_feature && _feature->canAcceptDrag(event->mimeData()))
    {
        event->acceptProposedAction();
    }
    else
    {
        event->ignore();
    }
}

void NodeDropTargetFeature::_DropLabel::dragLeaveEvent(QDragLeaveEvent* event)
{
    qDebug() << "NodeDropTargetFeature::_DropLabel: DragLeave event";
    setStyleSheet(_originalStyleSheet); // Restore original style
    setText(""); // Clear text
    event->accept();
}

void NodeDropTargetFeature::_DropLabel::dropEvent(QDropEvent* event)
{
    qDebug() << "NodeDropTargetFeature::_DropLabel: Drop event";

    if (_feature && _feature->canAcceptDrag(event->mimeData())) {
        event->acceptProposedAction();
        setStyleSheet("background-color: darkseagreen; border: 2px solid green; color: green; font-weight: bold;");
        setText("Processing...");

        if (_feature->handleDrop(event->mimeData())) // Call the feature's handleDrop
        {
            setStyleSheet("background-color: darkseagreen; border: 2px solid green; color: green; font-weight: bold;");
            setText("Accepted!");
        }
        else
        {
            setStyleSheet("background-color: salmon; border: 2px solid darkred; color: red; font-weight: bold;");
            setText("Failed!");
        }
    }
    else
    {
        setStyleSheet("background-color: salmon; border: 2px solid darkred; color: red; font-weight: bold;");
        setText("Drop Failed!");
        event->ignore();
    }

    // Restore original style after a short delay
    QTimer::singleShot(1000, this, [this](){
        setStyleSheet(_originalStyleSheet);
        setText("");
    });
}


// --- NodeDropTargetFeature Implementation ---

NodeDropTargetFeature::NodeDropTargetFeature()
    : _dropWidget(new _DropLabel(this)) // Pass 'this' (NodeDropTargetFeature*) to the custom QLabel's constructor
{
    // All _dropWidget setup is now handled within _DropLabel's constructor
}

NodeDropTargetFeature::~NodeDropTargetFeature()
{
    // The _dropWidget is created with 'new _DropLabel(this)', so it must be deleted.
    // Ensure that it's safe to delete here. If _dropWidget is parented to another QWidget
    // in the GUI (e.g., in a NodeDelegateModel's embeddedWidget), Qt's parent-child
    // ownership model will typically handle its deletion. However, explicitly
    // deleting it here adds robustness if ownership is not strictly guaranteed by a parent.
    delete _dropWidget;
}

QWidget* NodeDropTargetFeature::getDropWidget() const
{
    return _dropWidget;
}
