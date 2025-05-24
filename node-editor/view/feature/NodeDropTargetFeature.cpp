#include "NodeDropTargetFeature.h"
#include <QDebug>

NodeDropTargetFeature::NodeDropTargetFeature():
      _dropWidget(new QLabel()) // Use QLabel for text display during drag
{
    // Initial setup for the drop widget
    _dropWidget->setAcceptDrops(true);
    _dropWidget->setAlignment(Qt::AlignCenter);
    _dropWidget->setMinimumSize(100, 50); // Give it a reasonable default size
    _dropWidget->setText(""); // Start with no text
    _dropWidget->setStyleSheet("background-color: transparent; border: none;"); // Initially transparent and no border
    _originalStyleSheet = _dropWidget->styleSheet(); // Save original style

    // Install event filter to capture drag and drop events on _dropWidget
    _dropWidget->installEventFilter(this);
}

QWidget* NodeDropTargetFeature::getDropWidget() const
{
    return _dropWidget;
}

bool NodeDropTargetFeature::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == _dropWidget)
    {
        if (event->type() == QEvent::DragEnter) {
            dragEnterEvent(static_cast<QDragEnterEvent*>(event));
            return true; // Event handled
        } else if (event->type() == QEvent::DragMove) {
            dragMoveEvent(static_cast<QDragMoveEvent*>(event));
            return true; // Event handled
        } else if (event->type() == QEvent::DragLeave) {
            dragLeaveEvent(static_cast<QDragLeaveEvent*>(event));
            return true; // Event handled
        } else if (event->type() == QEvent::Drop) {
            dropEvent(static_cast<QDropEvent*>(event));
            return true; // Event handled
        }
    }
    return QObject::eventFilter(watched, event); // Pass on other events
}

void NodeDropTargetFeature::dragEnterEvent(QDragEnterEvent* event)
{
    qDebug() << "NodeDropTargetFeature: DragEnter event";
    if (canAcceptDrag(event->mimeData()))
    {
        event->acceptProposedAction();
        _dropWidget->setStyleSheet("background-color: #888; font-weight: bold; color: #ccc;");
        _dropWidget->setText("Drop Here");
        qDebug() << "  Drag Accepted by Feature.";
    }
    else
    {
    	event->acceptProposedAction();
        _dropWidget->setStyleSheet("background-color: #ffe0e0; font-weight: bold; color: red;");
        _dropWidget->setText("Cannot Drop");
        qDebug() << "  Drag Rejected by Feature.";
    }
}

void NodeDropTargetFeature::dragMoveEvent(QDragMoveEvent* event)
{
    qDebug() << "NodeDropTargetFeature: DragMove event";
    if (canAcceptDrag(event->mimeData()))
    {
        event->acceptProposedAction();
        // Style already set by dragEnterEvent
    }
    else
    {
        event->ignore();
    }
}

void NodeDropTargetFeature::dragLeaveEvent(QDragLeaveEvent* event)
{
    qDebug() << "NodeDropTargetFeature: DragLeave event";
    _dropWidget->setStyleSheet(_originalStyleSheet); // Restore original style
    _dropWidget->setText(""); // Clear text
    event->accept();
}

void NodeDropTargetFeature::dropEvent(QDropEvent* event)
{
    qDebug() << "NodeDropTargetFeature: Drop event";

	if (canAcceptDrag(event->mimeData())) {
		_dropWidget->setStyleSheet("background-color: darkseagreen; border: 2px solid green; color: green; font-weight: bold;"); // Green for success
		_dropWidget->setText("Accepted!");
		event->acceptProposedAction();

		// handle process may cost some time ...
		if (!handleDrop(event->mimeData()))
		{
			_dropWidget->setStyleSheet("background-color: salmon; border: 2px solid darkred; color: red; font-weight: bold;"); // Red for failure
			_dropWidget->setText("Fail to Handle!");
		}
	}
    else
    {
        _dropWidget->setStyleSheet("background-color: salmon; border: 2px solid darkred; color: red; font-weight: bold;"); // Red for failure
        _dropWidget->setText("Drop Failed!");
        event->ignore();
    }

    // Restore original style after a short delay
    QTimer::singleShot(1000, this, [this](){
        _dropWidget->setStyleSheet(_originalStyleSheet);
        _dropWidget->setText(""); // Clear text after feedback
    });
}
