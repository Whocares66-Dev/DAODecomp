// The original translation unit of the object 0x004E29C0..0x004E37B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ECFileAccess/JPGFileAccess.h"
#include <windows.h>
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include <string.h>
#include "ECBase/ECDynArray.h"
#include "CClientOptions.h"
#include "EclipseGame.h"
#include "LocString.h"
#include "LockerUploadRequest.h"
#include "LockerManager.h"
#include "OnlineFeatures.h"

extern CClientOptions *g_ClientOptions;

template <class T> T &WStringMap<T>::GetFoundValue(const FindResult &result)
{
    return result.found ? result.it->second : defaultValue;
}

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

extern const unsigned char DAT_00AF0460;
extern const unsigned int DAT_00AF0440;
extern const int DAT_00AF0454;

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

// FUNCTION: 0x004E29C0
void ECFileAccess::JPGFileAccess::PatchExifTemplate(int arg)
{
    unsigned int v = (unsigned int)(arg + 0x60);
    s_exifTemplate.segmentLength[0] = (unsigned char)(v >> 8);
    s_exifTemplate.segmentLength[1] = (unsigned char)v;
    s_exifTemplate.softwareCount = 0x14;
    s_exifTemplate.exifIfdOffset = 0x3a;
    s_exifTemplate.makerNoteCount = arg + 8;
    s_exifTemplate.makerNoteOffset = 0x4c;
}

// FUNCTION: 0x004E2A10
bool ECFileAccess::JPGFileAccess::ReadExifSoftwareTag(void *p, unsigned int a, unsigned int b)
{
    isDragonAgeImage = 0;
    if (memcmp(reinterpret_cast<char *>(p) + a, "Dragon Age: Origins", b) == 0)
        isDragonAgeImage = 1;
    return isDragonAgeImage;
}

// FUNCTION: 0x004E2AC0
int OnlineFeatures::QueueLockerUpload(LockerUploadRequest req)
{
    if (storeAvailable != 0 && lockerManager != 0)
    {
        return lockerManager->QueueUpload(req);
    }
    return -1;
}

// FUNCTION: 0x004E2B70
void ECFileAccess::JPGFileAccess::SerializeScreenshotInfo(const ImageTextInfo *info, ECBase::ECString *out)
{
    ImageTextIterator iter;
    *out = "";
    if (BeginInfo(info, iter))
    {
        while (iter.valid)
        {
            const ECBase::ECString &value = GetValue(info, iter);
            if (value.length() != 0)
            {
                out->append(((GetKey(info, iter) + L"^") + value) + L"~");
            }
            NextInfo(info, iter);
        }
    }
}

// FUNCTION: 0x004E2D30
bool ECFileAccess::JPGFileAccess::WriteExif(const ImageTextInfo *arg)
{
    const ImageTextInfo *a = arg;
    if (handle == (HANDLE)-1)
    {
        return false;
    }
    ECBase::ECString info;
    SerializeScreenshotInfo(a, &info);
    unsigned int sz = info.size() * 2;
    PatchExifTemplate(sz);
    unsigned int fileSize = Size();
    unsigned int writeLen = fileSize;
    unsigned char *buffer;
    Seek(DAT_00AF0460, 0, 0);
    unsigned char flag = isDragonAgeImage;
    if (flag == 0)
    {
        buffer = (unsigned char *)::operator new(fileSize + sz + 0x5e);
        Read(buffer + sz + 0x5e, fileSize, 1);
    }
    else
    {
        unsigned char hdr[6];
        Read(hdr, 6, 1);
        unsigned short len = (unsigned short)((unsigned short)(hdr[4] << 8) + hdr[5]);
        fileSize = fileSize - len;
        buffer = (unsigned char *)::operator new(fileSize + sz + 0x60);
        __int64 distance = (int)len;
        Seek(DAT_00AF0460, (long)distance, (long)((unsigned __int64)distance >> 32));
        Read(buffer + sz + 0x60, fileSize, 1);
        writeLen = fileSize + 2;
    }
    memcpy(buffer, &s_exifTemplate, 0x32);

    memcpy(buffer + 0x32, "Dragon Age: Origins", 20);
    memcpy(buffer + 0x46, &s_exifTemplate.exifEntryCount, 0x1a);

    const void *src = info.c_str();
    memcpy(buffer + 0x60, src, sz);
    Seek(DAT_00AF0460, 0, 0);
    Write(buffer, writeLen + 0x5e + sz, 1);
    ::operator delete(buffer);
    return true;
}

// FUNCTION: 0x004E2F30
void ECFileAccess::JPGFileAccess::WriteExifIfAny(ImageTextInfo *arg)
{
    if (arg != 0)
    {
        WriteExif(arg);
    }
}

typedef WStringMap<ECBase::ECString> ImageTextMap;

typedef ImageTextMap::Map::_Mybase ImageTextTree;

// FUNCTION: 0x004E2F50 std::_Tree<ECBase::ECString>::find
template ImageTextTree::iterator ImageTextTree::find(const key_type &key);

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
}

// The image-text lookup adds a found flag to the checked tree iterator.
// FUNCTION: 0x004E2FD0 WStringMap<ECBase::ECString>::Find
template ImageTextMap::FindResult ImageTextMap::Find(const ECBase::ECString &key);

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

// FUNCTION: 0x004E3030
void ECFileAccess::JPGFileAccess::PostScreenshotToOnlineFeatures(ImageTextInfo *info)
{
    if (!g_ClientOptions || !info || !g_ClientOptions->autoUploadScreenshot.Get() || !EclipseGame::Get())
        return;

    bool found;
    ImageTextMap::FindResult result = CopyImageTextLookup(info->Find(L"Type"), found);
    if (!found)
        return;

    ECBase::ECString &type = info->GetFoundValue(result);
    int kind;
    bool firstMatch = (type == *LocString(0x61bbc).GetText());
    if (firstMatch)
    {
        kind = 5;
    }
    else
    {
        bool secondMatch = (type == *LocString(0x61bbb).GetText());
        if (!secondMatch)
            return;
        kind = 6;
    }
    UploadScreenshot(name, kind);
}

// FUNCTION: 0x004E3280
void ECFileAccess::JPGFileAccess::ParseScreenshotInfo(ECBase::ECString *text)
{
    imageText.map.clear();

    ECBase::ECDynArray<ECBase::ECString> records(0);
    text->Split(L"~", &records);
    if (records.size() < 2)
    {
        records.Clear(false);
        text->Split(L"\x00a7", &records);
    }

    ECBase::ECDynArray<ECBase::ECString> fields(0);
    for (unsigned int i = 0; i < records.size(); ++i)
    {
        records[i].Split(L"^", &fields);
        if (fields.size() != 2)
        {
            fields.Clear(false);
            records[i].Split(L"\x00ab", &fields);
        }
        if (fields.size() > 1)
        {
            imageText.map[fields[0]] = fields[1];
        }
        fields.Clear(false);
    }
}

// FUNCTION: 0x004E34C0
bool ECFileAccess::JPGFileAccess::ReadExifMakerNote(void *p, unsigned int a, unsigned int b)
{
    char *src = (char *)p + a;
    if (strcmp(src, "UNICODE") != 0)
        return false;
    unsigned int offset = a + b;
    unsigned short saved = *(unsigned short *)(reinterpret_cast<char *>(p) + offset);
    *(unsigned short *)(reinterpret_cast<char *>(p) + offset) = 0;
    ECBase::ECString s((wchar_t *)(src + 8));
    *(unsigned short *)(reinterpret_cast<char *>(p) + offset) = saved;
    ParseScreenshotInfo(&s);
    return true;
}

// FUNCTION: 0x004E3590
bool ECFileAccess::JPGFileAccess::ReadExifIfd(void *p, int offset)
{
    char *base = (char *)p;
    bool ok = true;
    unsigned short raw = *(unsigned short *)(base + offset);
    unsigned char *entry = (unsigned char *)(base + offset + 2);
    if (raw > 0)
    {
        unsigned int count = raw;
        do
        {
            unsigned int tag = *(unsigned short *)entry;
            bool r;
            switch (tag)
            {
            case 0x131:
                r = ReadExifSoftwareTag(p, *(unsigned int *)(entry + 8), *(unsigned int *)(entry + 4));
                break;
            case 0x8769:
                r = ReadExifIfd(p, *(int *)(entry + 8));
                break;
            case 0x927c:
                r = ReadExifMakerNote(p, *(unsigned int *)(entry + 8), *(unsigned int *)(entry + 4));
                break;
            default:
                entry += 12;
                continue;
            }
            ok = ok & r;
            entry += 12;
        } while (--count != 0);
    }
    return ok;
}

// FUNCTION: 0x004E3620
bool ECFileAccess::JPGFileAccess::ReadExifBlock(unsigned int size)
{
    bool result = false;
    short *p = (short *)::operator new(size);
    if (p != 0)
    {
        Read(p, size, 1);
        result = false;
        if (*p == 0x4949)
        {
            result = ReadExifIfd(p, 8);
        }
        ::operator delete(p);
    }
    return result;
}

// FUNCTION: 0x004E3670
bool ECFileAccess::JPGFileAccess::ReadExif()
{
    unsigned char buf[12];
    Seek(DAT_00AF0460, 0, 0);
    Read(buf, 0xc, 1);
    if (*(int *)&buf[0] == (int)0xe1ffd8ff && *(int *)&buf[6] == 0x66697845)
    {
        unsigned int len = (unsigned int)buf[4] * 0x100 + (unsigned int)buf[5] - 8;
        return ReadExifBlock(len);
    }
    return false;
}

// FUNCTION: 0x004E3700
ECFileAccess::JPGFileAccess::JPGFileAccess(void *path, void *b, void *c, void *d)
    : FileAccess(*(ECBase::ECString *)path, (unsigned int)b, (unsigned int)c, (int)d), isDragonAgeImage(0),
      imageText(ECBase::ECString())
{
    name = *(ECBase::ECString *)path;
    ReadExif();
}
