#pragma once
#include <stddef.h>
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "ECBase/ECString.h"

namespace ECFileAccess
{
// One 12-byte entry of an EXIF (TIFF) image file directory, after the directory's 16-bit entry count:
// ReadExifIfd (0x004E3590) reads the tag, and the count and value/offset words of the Software (0x131),
// Exif IFD pointer (0x8769) and MakerNote (0x927C) entries.
struct ExifIfdEntry
{
    unsigned short tag;  // +0x0
    unsigned short type; // +0x2
    unsigned int count;  // +0x4
    unsigned int value;  // +0x8: the value, or its offset from the TIFF header
};

class JPGFileAccess : public FileAccess
{
  public:
    virtual ~JPGFileAccess(); // slot 0, 0x00495A30 (scalar deleting)
    JPGFileAccess(const ECBase::ECString &path, unsigned int access, unsigned int disposition,
                  int accessHint);                                                                        // 0x004E3700
    void PatchExifTemplate(int arg);                                                                      // 0x004E29C0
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
