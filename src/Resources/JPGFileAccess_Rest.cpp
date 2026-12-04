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

#pragma intrinsic(memcmp)

extern const unsigned char DAT_00AF0460;

// FUNCTION: 0x00495990
ECFileAccess::JPGFileAccess::~JPGFileAccess()
{
    imageText.map.clear();
}

extern CClientOptions *g_ClientOptions;

typedef WStringMap<ECBase::ECString> ImageTextMap;
typedef ImageTextMap::Map::_Mybase ImageTextTree;

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
}

ECFileAccess::JPGFileAccess::ExifTemplate ECFileAccess::JPGFileAccess::s_exifTemplate = {
    {0xFF, 0xD8},
    {0xFF, 0xE1},
    {0, 0},
    {'E', 'x', 'i', 'f', 0, 0},
    {'I', 'I'},
    0x2A,
    8,
    2,
    0x131,
    2,
    0,
    0x26,
    0x8769,
    4,
    1,
    0,
    0,
    1,
    0x927C,
    7,
    0,
    0,
    0,
    {'U', 'N', 'I', 'C', 'O', 'D', 'E', 0}};
