// MimeTypes.h
#pragma once
#include <QString>

// Define custom MIME type base
const QString DRAGGABLE_NODE_DATA_MIME_TYPE_BASE = QLatin1String("application/x-customnodedata");

// Define specific keys for the data within the MIME type
const QString MIME_TYPE_KEY_TYPEID = DRAGGABLE_NODE_DATA_MIME_TYPE_BASE + QLatin1String("/typeid");
const QString MIME_TYPE_KEY_TYPENAME = DRAGGABLE_NODE_DATA_MIME_TYPE_BASE + QLatin1String("/typename");
const QString MIME_TYPE_KEY_VALUE = DRAGGABLE_NODE_DATA_MIME_TYPE_BASE + QLatin1String("/value");
const QString MIME_TYPE_KEY_BINARY_VALUE  = DRAGGABLE_NODE_DATA_MIME_TYPE_BASE + QLatin1String("/binary_value");
