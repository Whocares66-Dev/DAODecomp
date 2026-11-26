#include "ECFileAccess/JPGFileAccess.h"
#include <windows.h>
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include <string.h>
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/ImageTextInfo.h"  // verified class header (tools/adopt.py)

struct ImageTextIterator {
    std::map<ECBase::ECString, ECBase::ECString>::const_iterator it;
    bool valid;
    __forceinline ImageTextIterator() : it() {}
};

static __forceinline bool BeginInfo(const ECFileAccess::ImageTextInfo* info, ImageTextIterator& iter)
{
    if (info->entries.size() != 0) {
        iter.it = info->entries.begin();
        iter.valid = true;
        return true;
    }
    return false;
}

static __forceinline const ECBase::ECString& GetKey(const ECFileAccess::ImageTextInfo* info, const ImageTextIterator& iter)
{
    return iter.valid ? iter.it->first : info->defaultKey;
}

static __forceinline const ECBase::ECString& GetValue(const ECFileAccess::ImageTextInfo* info, const ImageTextIterator& iter)
{
    return iter.valid ? iter.it->second : info->defaultValue;
}

static __forceinline void NextInfo(const ECFileAccess::ImageTextInfo* info, ImageTextIterator& iter)
{
    if (iter.valid) {
        ++iter.it;
        if (iter.it == info->entries.end())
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


// From src/Resources/0x00495990_ECFileAccess_JPGFileAccess_JPGFileAccess.cpp

// FUNCTION: 0x00495990
ECFileAccess::JPGFileAccess::~JPGFileAccess()
{
    imageText.entries.clear();
}

// From src/Resources/0x004E29C0_ECFileAccess_JPGFileAccess_PatchExifTemplate.cpp
// FUNCTION: 0x004E29C0
void __stdcall ECFileAccess::JPGFileAccess::PatchExifTemplate(int arg)
{
    unsigned int v = (unsigned int)(arg + 0x60);
    DAT_00bf4a84 = (unsigned char)(v >> 8);
    DAT_00bf4a85 = (unsigned char)v;
    DAT_00bf4a9a = 0x14;
    DAT_00bf4aaa = 0x3a;
    DAT_00bf4ab8 = arg + 8;
    DAT_00bf4abc = 0x4c;
}

// From src/Resources/0x004E2A10_ECFileAccess_JPGFileAccess_ReadExifSoftwareTag.cpp
// FUNCTION: 0x004E2A10
unsigned char ECFileAccess::JPGFileAccess::ReadExifSoftwareTag(void* p, unsigned int a, unsigned int b)
{
    isDragonAgeImage = 0;
    if (memcmp((char*)p + a, "Dragon Age: Origins", b) == 0)
        isDragonAgeImage = 1;
    return isDragonAgeImage;
}

// From src/Resources/0x004E3620_ECFileAccess_JPGFileAccess_ReadExifBlock.cpp
// FUNCTION: 0x004E3620
bool ECFileAccess::JPGFileAccess::ReadExifBlock(unsigned int size)
{
    bool result = false;
    short* p = (short*)::operator new(size);
    if (p != 0) {
        Read(p, size, 1);
        result = false;
        if (*p == 0x4949) {
            result = ReadExifIfd(p, 8);
        }
        ::operator delete(p);
    }
    return result;
}

// From src/Resources/0x004E3670_ECFileAccess_JPGFileAccess_ReadExif.cpp
// FUNCTION: 0x004E3670
bool ECFileAccess::JPGFileAccess::ReadExif()
{
    unsigned char buf[12];
    Seek(DAT_00af0460, 0, 0);
    Read(buf, 0xc, 1);
    if (*(int*)&buf[0] == (int)0xe1ffd8ff && *(int*)&buf[6] == 0x66697845) {
        unsigned int len = (unsigned int)buf[4] * 0x100 + (unsigned int)buf[5] - 8;
        return ReadExifBlock(len);
    }
    return false;
}

// From src/Resources/0x004E3700_ECFileAccess_JPGFileAccess_JPGFileAccess.cpp
// FUNCTION: 0x004E3700
ECFileAccess::JPGFileAccess::JPGFileAccess(void* path, void* b, void* c, void* d)
    : FileAccess(*(ECBase::ECString*)path, (unsigned int)b, (unsigned int)c, (int)d), isDragonAgeImage(0), imageText(ECBase::ECString())
{
    name = *(ECBase::ECString*)path;
    ReadExif();
}

// From src/Resources/0x004E2B70_ECFileAccess_JPGFileAccess_SerializeScreenshotInfo.cpp
// FUNCTION: 0x004E2B70
void __stdcall ECFileAccess::JPGFileAccess::SerializeScreenshotInfo(const ImageTextInfo* info, ECBase::ECString* out)
{
    ImageTextIterator iter;
    *out = "";
    if (BeginInfo(info, iter)) {
        while (iter.valid) {
            const ECBase::ECString& value = GetValue(info, iter);
            if (value.length() != 0) {
                out->append(((GetKey(info, iter) + L"^") + value) + L"~");
            }
            NextInfo(info, iter);
        }
    }
}
