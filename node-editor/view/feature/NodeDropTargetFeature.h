#pragma once

#include <QtWidgets/QLabel>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDragLeaveEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QEvent>
#include <QTimer> // For singleShot

// Forward declaration of NodeDropTargetFeature for _DropLabel
class NodeDropTargetFeature;

/**
 * @brief A feature class that provides a droppable QWidget for node models.
 *
 * This class manages a QLabel to act as a drop target. Inheriting classes
 * implement virtual methods to define custom drag acceptance and drop handling logic.
 * This feature handles visual feedback for drag operations.
 *
 * NOTE: This class does NOT inherit QObject to avoid the diamond problem
 * when used with NodeDelegateModel which already inherits QObject.
 */
class NodeDropTargetFeature
{
public:
    NodeDropTargetFeature();
    virtual ~NodeDropTargetFeature();

    /**
     * @brief Get the QWidget that acts as the drop target.
     * Inheriting classes should embed this widget into their UI.
     * @return A pointer to the droppable QWidget.
     */
    QWidget* getDropWidget() const;

protected:
    /**
     * @brief Pure virtual function to be implemented by subclasses.
     * Determines if the drag data can be accepted by this drop target.
     * This is called during dragEnterEvent and dragMoveEvent.
     * @param mimeData The QMimeData object from the drag event.
     * @return True if the data can be accepted, false otherwise.
     */
    virtual bool canAcceptDrag(const QMimeData* mimeData) const = 0;

    /**
     * @brief Pure virtual function to be implemented by subclasses.
     * Handles the processing of the dropped QMimeData.
     * This is called during dropEvent.
     * @param mimeData The QMimeData object from the drop event.
     * @return True if the drop was successfully processed, false otherwise.
     */
    virtual bool handleDrop(const QMimeData* mimeData) = 0;

private:
    // Nested QLabel subclass for drag and drop handling
    class _DropLabel : public QLabel
    {
    public:
        // Constructor takes a pointer to the owning NodeDropTargetFeature instance
        explicit _DropLabel(NodeDropTargetFeature* feature, QWidget* parent = nullptr);

    protected:
        // Override QWidget's drag and drop event handlers
        void dragEnterEvent(QDragEnterEvent* event) override;
        void dragMoveEvent(QDragMoveEvent* event) override;
        void dragLeaveEvent(QDragLeaveEvent* event) override;
        void dropEvent(QDropEvent* event) override;

    private:
        // Pointer to the NodeDropTargetFeature instance that owns this widget
        // and provides the canAcceptDrag/handleDrop logic.
        NodeDropTargetFeature* _feature;

        // Save original style for visual feedback
        QString _originalStyleSheet;
    };

    _DropLabel* _dropWidget; // An instance of our custom QLabel
};