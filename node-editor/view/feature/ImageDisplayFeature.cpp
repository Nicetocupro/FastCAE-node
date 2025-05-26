#include "ImageDisplayFeature.h"
#include <QtCore/QJsonObject>
#include <QDebug>

void ImageDisplayFeature::ensureLabelExists() {
     if (!_imageLabel) {
        _imageLabel = new QLabel();
        _imageLabel->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
        _imageLabel->setStyleSheet("background-color: transparent;");
        _imageLabel->setMinimumSize(50, 50);
        _imageLabel->setMaximumSize(200, 200);
        // Event filter must be installed by the inheriting QObject class
     }
}

void ImageDisplayFeature::updatePixmapScale() {
    if (_imageLabel && !_pixmap.isNull()) {
         _imageLabel->setPixmap(_pixmap.scaled(_imageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}


bool ImageDisplayFeature::setImageVisible(bool visible)
{
    if (_imageVisible == visible) return false; // No change

    _imageVisible = visible;

    if (_imageVisible) {
        ensureLabelExists(); // Create if it doesn't exist
        // Try setting pixmap if already loaded or path exists
        if (!_pixmap.isNull()) {
             updatePixmapScale();
        } else if (!_imagePath.isEmpty()) {
             setImagePath(_imagePath); // Reload path if needed
        } else {
             _imageLabel->setText("[Image]"); // Placeholder
        }
    }
    // If hiding, the widget pointer returned by the main delegate will become null
    return true; // State changed
}

bool ImageDisplayFeature::setImagePath(const QString &qrcPath)
{
    if (_imagePath == qrcPath && !_pixmap.isNull() && !qrcPath.isEmpty()) return true; // No change needed

    _imagePath = qrcPath;
    bool success = false;
    if (!_imagePath.isEmpty() && _imagePath.startsWith(":")) {
        success = _pixmap.load(_imagePath);
    } else {
        _pixmap = QPixmap(); // Clear if path is invalid/empty
        _imagePath.clear(); // Clear invalid path
    }

    if (_imageVisible) { // Update label only if currently visible
         ensureLabelExists();
        if (!success) {
             _pixmap = QPixmap(); // Ensure pixmap is cleared
             _imageLabel->setText("Error: Load failed\n" + _imagePath.mid(_imagePath.lastIndexOf('/') + 1));
             _imageLabel->setPixmap(QPixmap());
        } else {
            updatePixmapScale();
        }
    }
    return success;
}

QJsonObject ImageDisplayFeature::saveImageState() const
{
    QJsonObject state;
    state["img_visible"] = _imageVisible;
    state["img_path"] = _imagePath;
    return state;
}

void ImageDisplayFeature::loadImageState(const QJsonObject &json)
{
     // Load path first, then visibility to ensure label updates correctly
     setImagePath(json.value("img_path").toString());
     setImageVisible(json.value("img_visible").toBool(false));
}

bool ImageDisplayFeature::handleImageEventFilter(QObject *object, QEvent *event)
{
    if (_imageVisible && object == _imageLabel && event->type() == QEvent::Resize) {
        updatePixmapScale();
        // Return false typically, let the main object handle propagation
        // Return true ONLY if you want to consume the event completely here
        return false;
    }
    return false; // Event not handled here
}