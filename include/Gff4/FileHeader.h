#pragma once

namespace Gff4
{
// The header of a GFF4 image: the same 0x1c bytes begin every file, template image and resource view.
struct FileHeader
{
    void SetPlatform(int value);                       // 0x0041CD70 (folded Stub::SetDword_0x8)
    void SetFileTypeAndVersion(int type, int version); // 0x00899700 (folded with CLCDBase::SetOrigin(POINT))

    // Template and field tables use image-relative byte offsets.
    char *Bytes()
    {
        return reinterpret_cast<char *>(this);
    }

    char *Data()
    {
        return Bytes() + dataOffset;
    }

    unsigned int magic;       // +0x00 'GFF '
    unsigned int version;     // +0x04 'V4.0'
    unsigned int platform;    // +0x08 'PC  '
    unsigned int fileType;    // +0x0C
    unsigned int fileVersion; // +0x10
    unsigned int structCount; // +0x14
    unsigned int dataOffset;  // +0x18
};
} // namespace Gff4
