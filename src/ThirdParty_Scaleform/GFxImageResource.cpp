// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxImageResource.h"
#include "gfx/GFxImageResource.h"
#include "GFxImageFileInfoKeyData.h"
#include "GFxImageFileKeyInterface.h"
#include "gfx/GRefCount.h"

// The members below are GFxImageResource's inline members (the class header);
// the game has these out-of-line copies of them. The helper calls them with
// inlining off, so this file emits them for the check.
// FUNCTION: 0x00518760 GFxImageResource::GetWidth

// FUNCTION: 0x00518780 GFxImageResource::GetHeight

#pragma inline_depth(0)
UInt EmitGFxImageResource(GFxImageResource *a)
{
    return a->GetWidth() + a->GetHeight();
}
#pragma inline_depth()

// FUNCTION: 0x0097AD70
GFxImageFileInfoKeyData::GFxImageFileInfoKeyData(Ref *a, Ref *b, Ref *c) throw()
{
    SetRefCountMode(1);
    pFileInfo = reinterpret_cast<GRefCountBaseImpl *>(a);
    pFileOpener = reinterpret_cast<GRefCountBaseImpl *>(b);
    pImageCreator = reinterpret_cast<GRefCountBaseImpl *>(c);
}

// The exe shares these two with the other key interfaces' (0x009CED30, 0x0095EB50).
void GFxImageFileKeyInterface::AddRef(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->AddRef();
}

void GFxImageFileKeyInterface::Release(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->Release();
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
GFxResourceKey::KeyType GFxImageFileKeyInterface::GetKeyType(void *) const
{
    return (GFxResourceKey::KeyType)2;
}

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

// FUNCTION: 0x0097AED0
const char *GFxImageFileKeyInterface::GetFileURL(GFxResourceKey::KeyHandle p) const
{
    GFxImageFileInfoKeyData *pdata = static_cast<GFxImageFileInfoKeyData *>(p);
    GFxImageFileInfo *pinfo = static_cast<GFxImageFileInfo *>(pdata->pFileInfo.GetPtr());
    return pinfo->FileName.ToCStr();
}

GFxImageFileKeyInterface g_GFxImageFileKeyInterface;

// Creates resource key for image file information.
// FUNCTION: 0x0097AEE0
GFxResourceKey GFxImageResource::CreateImageFileKey(GFxImageFileInfo *pfileInfo, GFxFileOpener *pfileOpener,
                                                    GFxImageCreator *pimageCreator)
{
    GPtr<GFxImageFileInfoKeyData> pdata =
        *new GFxImageFileInfoKeyData((Ref *)pfileInfo, (Ref *)pfileOpener, (Ref *)pimageCreator);
    return GFxResourceKey(&g_GFxImageFileKeyInterface, pdata);
}

// FUNCTION: 0x0097AF50 GFxImageFileInfoKeyData::`scalar deleting destructor'

// FUNCTION: 0x0097AD60 GFxImageFileKeyInterface::GetKeyType
// FUNCTION: 0x0097AE20 GFxImageFileKeyInterface::`scalar deleting destructor'
