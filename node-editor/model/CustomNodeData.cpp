#include "CustomNodeData.h"
#include "MimeTypes.h"

QMimeData* CustomNodeData::toMimeData() const
{
    QtNodes::NodeDataType currentType = this->type();
    QByteArray binaryData = this->toBinary();

    if (binaryData.isNull())
    {
        // Let's treat null QByteArray as definite failure from toBinary()
        qWarning() << "CustomNodeData::toMimeData() - toBinary() returned a null QByteArray for type:" << currentType.id
            << ". Cannot create valid MIME data.";
        return nullptr;
    }

    if (binaryData.isEmpty())
    {
        qWarning() << "CustomNodeData::toMimeData() - toBinary() returned an empty QByteArray for type:" << currentType.
            id
            << ". Cannot create valid MIME data.";
        return nullptr;
    }

    QMimeData* mimeData = new QMimeData();

    // Store type ID and name
    mimeData->setData(MIME_TYPE_KEY_TYPEID, currentType.id.toUtf8());
    mimeData->setData(MIME_TYPE_KEY_TYPENAME, currentType.name.toUtf8()); // Optional

    // Store custom binary representation
    mimeData->setData(MIME_TYPE_KEY_BINARY_VALUE, binaryData);
    qDebug() << "CustomNodeData::toMimeData() - Packaged Type:" << currentType.id
        << "Binary Data Size:" << binaryData.size() << "bytes.";

    qDebug() << "CustomNodeData::toMimeData() - Final MIME formats set:" << mimeData->formats();
    return mimeData;
}

std::shared_ptr<CustomNodeData> CustomNodeData::createFromMimeData(const QMimeData* mimeData)
{
    if (!mimeData)
    {
        qWarning() << "CustomNodeData::createFromMimeData - Input QMimeData is null.";
        return nullptr;
    }

    // 1. Extract Type ID
    if (!mimeData->hasFormat(MIME_TYPE_KEY_TYPEID))
    {
        qWarning() << "CustomNodeData::createFromMimeData - MIME data does not contain Type ID key:" <<
            MIME_TYPE_KEY_TYPEID;
        return nullptr;
    }
    
    QString typeId = QString::fromUtf8(mimeData->data(MIME_TYPE_KEY_TYPEID));
    if (typeId.isEmpty())
    {
        qWarning() << "CustomNodeData::createFromMimeData - Extracted Type ID is empty.";
        return nullptr;
    }
    qDebug() << "CustomNodeData::createFromMimeData - Attempting to create instance for Type ID:" << typeId;

    // 2. Create an instance of the data type
    std::shared_ptr<QtNodes::NodeData> baseDataInstance = DataTypeRegistry::instance().createDataInstance(typeId);
    if (!baseDataInstance)
    {
        qWarning() << "CustomNodeData::createFromMimeData - DataTypeRegistry failed to create instance for Type ID:" <<
            typeId;
        return nullptr;
    }

    std::shared_ptr<CustomNodeData> customDataInstance = std::dynamic_pointer_cast<CustomNodeData>(baseDataInstance);
    if (!customDataInstance)
    {
        qWarning() <<
            "CustomNodeData::createFromMimeData - Created instance is not a CustomNodeData subclass for Type ID:" <<
            typeId;
        return nullptr;
    }
    qDebug() << "CustomNodeData::createFromMimeData - Successfully created instance of type:" << customDataInstance->
        type().name;

    // 3. Extract custom binary data (QByteArray)
    if (!mimeData->hasFormat(MIME_TYPE_KEY_BINARY_VALUE))
    {
        qWarning() << "CustomNodeData::createFromMimeData - MIME data does not contain Binary Value key:" <<
            MIME_TYPE_KEY_BINARY_VALUE
            << "for Type ID:" << typeId;
        return nullptr;
    }
    
    QByteArray binaryData = mimeData->data(MIME_TYPE_KEY_BINARY_VALUE);
    // Note: An empty binaryData might be valid for some types (e.g., an empty list, default state).
    // The fromBinary method should handle this. We don't reject empty QByteArrays here
    // unless it's a specific requirement (e.g. binaryData.isNull() could still be checked).

    qDebug() << "CustomNodeData::createFromMimeData - Extracted binary data of size:" << binaryData.size() << "bytes.";

    // 4. Populate the new CustomNodeData instance using its fromBinary(QByteArray) method
    if (customDataInstance->fromBinary(binaryData))
    {
        qDebug() <<
            "CustomNodeData::createFromMimeData - Successfully set value from binary data on new instance. Type:" <<
            typeId;
        return customDataInstance;
    }
    else
    {
        qWarning() <<
            "CustomNodeData::createFromMimeData - customDataInstance->fromBinary() returned false for Type ID:" <<
            typeId;
        return nullptr; // fromBinary failed
    }
}


bool CustomNodeData::containsCustomNodeDataType(const QMimeData* mimeData)
{
	return mimeData && mimeData->hasFormat(MIME_TYPE_KEY_TYPEID);
}

bool CustomNodeData::containsExceptedNodeDataType(
	const QMimeData* mimeData, const QString& expectedTypeId)
{
	if (!containsCustomNodeDataType(mimeData)) {
		return false;
	}

	const QString draggedTypeId = QString::fromUtf8(mimeData->data(MIME_TYPE_KEY_TYPEID));
	if (draggedTypeId == expectedTypeId) {
		return true;
	}

	return nullptr;
}

std::shared_ptr<CustomNodeData> CustomNodeData::createFromMimeDataIfTypeMatches(
	const QMimeData* mimeData, const QString& expectedTypeId)
{
	if (containsExceptedNodeDataType(mimeData, expectedTypeId))
	{
		return createFromMimeData(mimeData);
	}
	return nullptr;
}
