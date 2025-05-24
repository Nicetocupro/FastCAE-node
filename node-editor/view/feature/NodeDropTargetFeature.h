#pragma once

#include <QWidget>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDragLeaveEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QTimer> // For temporary style feedback
#include <QLabel> // To use QLabel for the internal widget for display purposes

/**
 * @brief A feature class that provides a droppable QWidget for node models.
 *
 * Inheriting classes can embed the provided widget and override virtual
 * methods to define custom drag acceptance and drop handling logic.
 * This feature handles visual feedback for drag operations.
 */
class NodeDropTargetFeature : public QObject
{
    Q_OBJECT

public:
    NodeDropTargetFeature();
    virtual ~NodeDropTargetFeature() override = default;
	// delete _dropWidget;

    /**
     * @brief Get the QWidget that acts as the drop target.
     * Inheriting classes should embed this widget into their UI.
     * @return A pointer to the droppable QWidget.
     */
    QWidget* getDropWidget() const;

protected:
    // --- Virtual functions for subclasses to override ---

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

    // --- Event Filter for Drop Widget ---
    // This method intercepts events for _dropWidget
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    QLabel* _dropWidget; // The QWidget acting as the drop target. Using QLabel for text display.
    QString _originalStyleSheet;

    // Internal handlers for drag and drop events
    void dragEnterEvent(QDragEnterEvent* event);
    void dragMoveEvent(QDragMoveEvent* event);
    void dragLeaveEvent(QDragLeaveEvent* event);
    void dropEvent(QDropEvent* event);
};
