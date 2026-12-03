#include "GFxImageFileKeyInterface.h"
#include "GFxImageFileInfoKeyData.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GRefCount.h"

// The exe shares these two with the other key interfaces' (0x009CED30, 0x0095EB50).
void GFxImageFileKeyInterface::AddRef(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->AddRef();
}

void GFxImageFileKeyInterface::Release(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->Release();
}

// From src/ThirdParty_Scaleform/0x0097AE40_FUN_0097AE40.cpp
// FUNCTION: 0x0097AE40
size_t GFxImageFileKeyInterface::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    GFxImageFileInfoKeyData *pdata = static_cast<GFxImageFileInfoKeyData *>(hdata);
    GFxImageFileInfo *pinfo = static_cast<GFxImageFileInfo *>(pdata->pFileInfo.GetPtr());
    size_t hash = GFxString::BernsteinHashFunction(pinfo->FileName.ToCStr(), pinfo->FileName.GetSize(), 0x1505);
    size_t value =
        reinterpret_cast<size_t>(pdata->pImageCreator.GetPtr()) ^ reinterpret_cast<size_t>(pdata->pFileOpener.GetPtr());
    return (value >> 7) ^ static_cast<size_t>(pinfo->Format) ^ value ^ hash;
}

// From src/ThirdParty_Scaleform/0x0097AE80_FUN_0097AE80.cpp
// FUNCTION: 0x0097AE80
bool GFxImageFileKeyInterface::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    if (this != other.GetKeyInterface())
        return false;
    GFxImageFileInfoKeyData *pthisData = static_cast<GFxImageFileInfoKeyData *>(hdata);
    GFxImageFileInfoKeyData *potherData = static_cast<GFxImageFileInfoKeyData *>(other.GetKeyData());
    GFxImageFileInfo *pthisInfo = static_cast<GFxImageFileInfo *>(pthisData->pFileInfo.GetPtr());
    GFxImageFileInfo *potherInfo = static_cast<GFxImageFileInfo *>(potherData->pFileInfo.GetPtr());
    return pthisData->pFileOpener == potherData->pFileOpener && pthisData->pImageCreator == potherData->pImageCreator &&
           pthisInfo->FileName == potherInfo->FileName;
}

// From src/ThirdParty_Scaleform/0x0097AED0_FUN_0097AED0.cpp
// FUNCTION: 0x0097AED0
const char *GFxImageFileKeyInterface::GetFileURL(GFxResourceKey::KeyHandle p) const
{
    GFxImageFileInfoKeyData *pdata = static_cast<GFxImageFileInfoKeyData *>(p);
    GFxImageFileInfo *pinfo = static_cast<GFxImageFileInfo *>(pdata->pFileInfo.GetPtr());
    return pinfo->FileName.ToCStr();
}

GFxImageFileKeyInterface g_GFxImageFileKeyInterface;

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
GFxResourceKey::KeyType GFxImageFileKeyInterface::GetKeyType(void *) const
{
    return (GFxResourceKey::KeyType)2;
}
