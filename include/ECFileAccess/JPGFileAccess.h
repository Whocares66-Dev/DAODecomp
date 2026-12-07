#pragma once
#include <stddef.h>
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "ECBase/ECString.h"

namespace ECFileAccess
{
class JPGFileAccess : public FileAccess
{
  public:
    virtual ~JPGFileAccess();                             // slot 0, 0x00495A30 (scalar deleting)
    JPGFileAccess(ECBase::ECString *path, void *b, void *c, void *d); // 0x004E3700
    JPGFileAccess(const ECBase::ECString &path, unsigned int access, unsigned int disposition,
                  int accessHint);   // 0x004E3700
    void PatchExifTemplate(int arg); // 0x004E29C0
    void SerializeScreenshotInfo(const ImageTextInfo *info,
                                 ECBase::ECString *out);             // 0x004E2B70
    void ParseScreenshotInfo(ECBase::ECString *text);                // 0x004E3280
    bool ReadExif();                                                 // 0x004E3670
    bool ReadExifBlock(unsigned int size);                           // 0x004E3620
    bool ReadExifIfd(char *p, int offset);                           // 0x004E3590
    bool ReadExifMakerNote(char *p, unsigned int a, unsigned int b); // 0x004E34C0
    bool ReadExifSoftwareTag(char *p, unsigned int a,
                             unsigned int b);                 // 0x004E2A10
    bool WriteExif(const ImageTextInfo *info);                // 0x004E2D30
    void WriteExifIfAny(ImageTextInfo *arg);                  // 0x004E2F30
    void PostScreenshotToOnlineFeatures(ImageTextInfo *info); // 0x004E3030

#pragma pack(push, 1)
    // The Exif APP1 block of a screenshot: the template the writer patches (0x4C bytes at 0x00BF4A80).
    struct ExifTemplate
    {
        unsigned char soi[2];
        unsigned char app1[2];
        unsigned char segmentLength[2]; // big-endian, patched
        char exifId[6];
        char byteOrder[2];
        unsigned short tiffMagic;
        unsigned int ifd0Offset;
        unsigned short ifd0Count;
        unsigned short softwareTag;
        unsigned short softwareType;
        unsigned int softwareCount; // patched
        unsigned int softwareOffset;
        unsigned short exifIfdTag;
        unsigned short exifIfdType;
        unsigned int exifIfdCount;
        unsigned int exifIfdOffset; // patched
        unsigned int nextIfd;
        // from +0x32: copied to the block's +0x46
        unsigned short exifEntryCount;
        unsigned short makerNoteTag;
        unsigned short makerNoteType;
        unsigned int makerNoteCount;  // patched
        unsigned int makerNoteOffset; // patched
        unsigned int nextExifIfd;
        char userCommentCharset[8];
    };
#pragma pack(pop)
    static ExifTemplate s_exifTemplate;

    bool isDragonAgeImage; // +0x48
    char pad49[3];
    ImageTextInfo imageText; // +0x4C
    ECBase::ECString name;   // +0x90
};
} // namespace ECFileAccess
typedef char JPGFileAccess_size[sizeof(ECFileAccess::JPGFileAccess) == 0xAC ? 1 : -1];
typedef char JPGFileAccess_text[offsetof(ECFileAccess::JPGFileAccess, imageText) == 0x4C ? 1 : -1];
typedef char JPGFileAccess_name[offsetof(ECFileAccess::JPGFileAccess, name) == 0x90 ? 1 : -1];
