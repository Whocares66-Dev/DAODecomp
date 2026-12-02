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

// FUNCTION: 0x004E29C0
void ECFileAccess::JPGFileAccess::PatchExifTemplate(int arg)
{
    unsigned int v = (unsigned int)(arg + 0x60);
    DAT_00bf4a84 = (unsigned char)(v >> 8);
    DAT_00bf4a85 = (unsigned char)v;
    DAT_00bf4a9a = 0x14;
    DAT_00bf4aaa = 0x3a;
    DAT_00bf4ab8 = arg + 8;
    DAT_00bf4abc = 0x4c;
}

// FUNCTION: 0x004E2A10
bool ECFileAccess::JPGFileAccess::ReadExifSoftwareTag(void *p, unsigned int a, unsigned int b)
{
    isDragonAgeImage = 0;
    if (memcmp(reinterpret_cast<char *>(p) + a, "Dragon Age: Origins", b) == 0)
        isDragonAgeImage = 1;
    return isDragonAgeImage;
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
    Seek(DAT_00af0460, 0, 0);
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
        Seek(DAT_00af0460, (long)distance, (long)((unsigned __int64)distance >> 32));
        Read(buffer + sz + 0x60, fileSize, 1);
        writeLen = fileSize + 2;
    }
    memcpy(buffer, s_exifTemplate, 0x32);

    *(unsigned int *)(buffer + 0x32) = DAT_00af10c0;
    *(unsigned int *)(buffer + 0x36) = DAT_00af10c4;
    *(unsigned int *)(buffer + 0x3a) = DAT_00af10c8;
    *(unsigned int *)(buffer + 0x3e) = DAT_00af10cc;
    *(unsigned int *)(buffer + 0x42) = DAT_00af10d0;
    memcpy(buffer + 0x46, &DAT_00bf4ab2, 0x1a);

    const void *src = info.c_str();
    memcpy(buffer + 0x60, src, sz);
    Seek(DAT_00af0460, 0, 0);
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

extern CClientOptions *g_ClientOptions;

typedef WStringMap<ECBase::ECString> ImageTextMap;
typedef ImageTextMap::Map::_Mybase ImageTextTree;

template <> ImageTextTree::_Nodeptr ImageTextTree::_Lbound(const key_type &key) const;

// FUNCTION: 0x004E2F50 std::_Tree<ECBase::ECString>::find
template ImageTextTree::iterator ImageTextTree::find(const key_type &key);

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() throw()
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
    Seek(DAT_00af0460, 0, 0);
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

unsigned char ECFileAccess::JPGFileAccess::s_exifTemplate[0x32] = {
    0xFF, 0xD8, 0xFF, 0xE1, 0x00, 0x00, 0x45, 0x78, 0x69, 0x66, 0x00, 0x00, 0x49, 0x49, 0x2A, 0x00, 0x08,
    0x00, 0x00, 0x00, 0x02, 0x00, 0x31, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00,
    0x69, 0x87, 0x04, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
