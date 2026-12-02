#include "ECFileAccess/JPGFileAccess.h"
#include <windows.h>
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include <string.h>
#include "ECBase/ECDynArray.h"
#include "CClientOptions.h"
#include "EclipseGame.h"
#include "LockerUploadRequest.h"
#include "LocString.h"
#include "OnlineFeatures.h"

template <> std::vector<ECBase::ECString>::~vector();
#pragma intrinsic(memcmp)

struct ImageTextIterator
{
    std::map<ECBase::ECString, ECBase::ECString>::const_iterator it;
    bool valid;
    __forceinline ImageTextIterator() : it()
    {
    }
};

static __forceinline bool BeginInfo(const ECFileAccess::ImageTextInfo *info, ImageTextIterator &iter)
{
    if (info->map.size() != 0)
    {
        iter.it = info->map.begin();
        iter.valid = true;
        return true;
    }
    return false;
}

static __forceinline const ECBase::ECString &GetKey(const ECFileAccess::ImageTextInfo *info,
                                                    const ImageTextIterator &iter)
{
    return iter.valid ? iter.it->first : info->name;
}

static __forceinline const ECBase::ECString &GetValue(const ECFileAccess::ImageTextInfo *info,
                                                      const ImageTextIterator &iter)
{
    return iter.valid ? iter.it->second : info->defaultValue;
}

static __forceinline void NextInfo(const ECFileAccess::ImageTextInfo *info, ImageTextIterator &iter)
{
    if (iter.valid)
    {
        ++iter.it;
        if (iter.it == info->map.end())
            iter.valid = false;
    }
}

extern unsigned char DAT_00bf4a84;

extern unsigned char DAT_00bf4a85;

extern int DAT_00bf4a9a;

extern int DAT_00bf4aaa;

extern int DAT_00bf4ab8;

extern int DAT_00bf4abc;

extern unsigned char DAT_00af0460;

extern unsigned int DAT_00af10c0, DAT_00af10c4, DAT_00af10c8, DAT_00af10cc, DAT_00af10d0;
extern unsigned char DAT_00bf4ab2;

// FUNCTION: 0x00495990
ECFileAccess::JPGFileAccess::~JPGFileAccess()
{
    imageText.map.clear();
}

extern CClientOptions *g_ClientOptions;

typedef WStringMap<ECBase::ECString> ImageTextMap;
typedef ImageTextMap::Map::_Mybase ImageTextTree;

template <> ImageTextTree::_Nodeptr ImageTextTree::_Lbound(const key_type &key) const;

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() throw()
{
    return this->value;
}

static __forceinline ImageTextMap::FindResult CopyImageTextLookup(const ImageTextMap::FindResult &other, bool &found)
{
    const ImageTextMap::FindResult::ImageTextLookupIterator position = other.it;
    found = other.found;
    return ImageTextMap::FindResult(position, found);
}

static __forceinline void UploadScreenshot(const ECBase::ECString &name, int kind)
{
    LockerUploadRequest request;
    request.fileName = name;
    request.description.Assign(L"Screenshot");
    request.resourceType = 0xce9;
    request.category = kind;
    request.directory.Assign(L"");
    request.overwrite = 1;
    request.silent = 1;
    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(request);
}

unsigned char ECFileAccess::JPGFileAccess::s_exifTemplate[0x32] = {
    0xFF, 0xD8, 0xFF, 0xE1, 0x00, 0x00, 0x45, 0x78, 0x69, 0x66, 0x00, 0x00, 0x49, 0x49, 0x2A, 0x00, 0x08,
    0x00, 0x00, 0x00, 0x02, 0x00, 0x31, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00,
    0x69, 0x87, 0x04, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
