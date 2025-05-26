#pragma once

#include <QtGui/QPixmap>
#include <QtWidgets/QLabel>
#include <QtCore/QString>
#include <QtCore/QObject> // For event filter base
#include <QtCore/QEvent>

// NOTE: This class does NOT inherit QObject itself to avoid multiple QObject inheritance issues.
// The final class inheriting this MUST be a QObject.

class ImageDisplayFeature
{
public:
    ImageDisplayFeature() : _imageLabel(nullptr), _imageVisible(false) {}
    virtual ~ImageDisplayFeature() { delete _imageLabel; } // Clean up label if created

    // --- Image API ---
    /**
     * @brief Sets the visibility of the image widget.
     * @param visible True to show, false to hide.
     * @return True if the widget state actually changed, false otherwise.
     */
    virtual bool setImageVisible(bool visible);
    bool isImageVisible() const { return _imageVisible; }

    /**
     * @brief Sets the QRC path for the image. Loads the image immediately if visible.
     * @param qrcPath The resource path (e.g., ":/images/my_icon.png").
     * @return True if the path was set and loaded successfully (if visible), false otherwise.
     */
    virtual bool setImagePath(const QString &qrcPath);
    QString imagePath() const { return _imagePath; }

    /**
     * @brief Returns the internal QLabel widget used for display.
     * @return Pointer to QLabel, or nullptr if not visible/created.
     */
    QLabel* getImageWidget() const { return _imageLabel; }

    // --- Persistence Helpers ---
    virtual QJsonObject saveImageState() const;
    virtual void loadImageState(const QJsonObject &json);

    // --- Event Handling Helper ---
    /**
     * @brief Helper to handle events specifically for the image label.
     * Call this from the main delegate model's eventFilter.
     * @param object The object that received the event.
     * @param event The event.
     * @return True if the event was handled (e.g., resize), false otherwise.
     */
    virtual bool handleImageEventFilter(QObject *object, QEvent *event);

protected:
    QLabel* _imageLabel = nullptr;
    QPixmap _pixmap;
    QString _imagePath;
    bool _imageVisible = false;

    // Helper to ensure label exists when needed
    void ensureLabelExists();
    // Helper to update pixmap scaling
    void updatePixmapScale();
};
