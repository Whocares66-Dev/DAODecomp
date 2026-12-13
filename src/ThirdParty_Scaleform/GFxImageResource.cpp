// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxImageResource.h"
#include "GFxImageFileInfoKeyData.h"
#include "GFxImageFileKeyInterface.h"

// FUNCTION: 0x0097AD70
GFxImageFileInfoKeyData::GFxImageFileInfoKeyData(GFxImageFileInfo *fileInfo, GFxFileOpener *fileOpener,
                                                 GFxImageCreator *imageCreator)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pFileInfo = fileInfo;
    pFileOpener = fileOpener;
    pImageCreator = imageCreator;
}

// The linker folded these with the other key interfaces at 0x009CED30 and 0x0095EB50.
void GFxImageFileKeyInterface::AddRef(GFxResourceKey::KeyHandle hdata)
{
    static_cast<GFxImageFileInfoKeyData *>(hdata)->AddRef();
}

void GFxImageFileKeyInterface::Release(GFxResourceKey::KeyHandle hdata)
{
    static_cast<GFxImageFileInfoKeyData *>(hdata)->Release();
}

// FUNCTION: 0x0097AD60
GFxResourceKey::KeyType GFxImageFileKeyInterface::GetKeyType(GFxResourceKey::KeyHandle) const
{
    return GFxResourceKey::Key_File;
}

// FUNCTION: 0x0097AE20 GFxImageFileKeyInterface::`scalar deleting destructor'

// FUNCTION: 0x0097AE40
size_t GFxImageFileKeyInterface::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    const GFxImageFileInfoKeyData *data = static_cast<const GFxImageFileInfoKeyData *>(hdata);
    const GFxImageFileInfo *info = data->pFileInfo;
    const size_t nameHash = GFxString::HashFunctor()(info->FileName);
    const size_t stateHash = size_t(data->pImageCreator.GetPtr()) ^ size_t(data->pFileOpener.GetPtr());
    return info->Format ^ nameHash ^ stateHash ^ (stateHash >> 7);
}

// FUNCTION: 0x0097AE80
bool GFxImageFileKeyInterface::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    if (this != other.GetKeyInterface())
        return false;
    const GFxImageFileInfoKeyData *data = static_cast<const GFxImageFileInfoKeyData *>(hdata);
    const GFxImageFileInfoKeyData *otherData = static_cast<const GFxImageFileInfoKeyData *>(other.GetKeyData());
    return data->pFileOpener == otherData->pFileOpener && data->pImageCreator == otherData->pImageCreator &&
           data->pFileInfo->FileName == otherData->pFileInfo->FileName;
}

// FUNCTION: 0x0097AED0
const char *GFxImageFileKeyInterface::GetFileURL(GFxResourceKey::KeyHandle hdata) const
{
    return static_cast<const GFxImageFileInfoKeyData *>(hdata)->pFileInfo->FileName.ToCStr();
}

// FUNCTION: 0x00AD4570 `dynamic initializer for 'g_GFxImageFileKeyInterface''
// FUNCTION: 0x00AD90D0 `dynamic atexit destructor for 'g_GFxImageFileKeyInterface''
GFxImageFileKeyInterface g_GFxImageFileKeyInterface;

// FUNCTION: 0x0097AEE0
GFxResourceKey GFxImageResource::CreateImageFileKey(GFxImageFileInfo *fileInfo, GFxFileOpener *fileOpener,
                                                    GFxImageCreator *imageCreator)
{
    GPtr<GFxImageFileInfoKeyData> data(new GFxImageFileInfoKeyData(fileInfo, fileOpener, imageCreator),
                                       GPtr<GFxImageFileInfoKeyData>::Adopt);
    return GFxResourceKey(&g_GFxImageFileKeyInterface, data);
}

// FUNCTION: 0x0097AF50 GFxImageFileInfoKeyData::`scalar deleting destructor'
