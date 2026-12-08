#pragma once
// TexManager::DDS: free functions (no this, no vftable, no RTTI; the Is* tests
// are cdecl, noinline) that read a DDS header's pixel format. Signatures from
// the matched definitions (src/*/0x0084AE70..0x0084B0E0): the argument is a
// DDS_PIXELFORMAT (the Is* tests read its flags at +4 and fourCC/masks at
// +8..), IsCubeMap takes the caps words and IsVolume the header.
namespace TexManager
{
struct DDSFormat;
struct DDSPixelFormat;
struct DDSFileHeader;
namespace DDS
{
bool IsDXT1(const DDSPixelFormat *ddspf);                   // 0x0084AE70
bool IsDXT3(const DDSPixelFormat *ddspf);                   // 0x0084AE90
bool IsDXT5(const DDSPixelFormat *ddspf);                   // 0x0084AEB0
bool IsATI2(const DDSPixelFormat *ddspf);                   // 0x0084AED0
bool IsCompressedFormatId(unsigned int formatId); // 0x0084AEF0
bool IsA8R8G8B8(const DDSPixelFormat *ddspf);               // 0x0084AF10
bool IsR8G8B8(const DDSPixelFormat *ddspf);                 // 0x0084AF60
bool IsX8R8G8B8(const DDSPixelFormat *ddspf);               // 0x0084AFA0
bool IsA4R4G4B4(const DDSPixelFormat *ddspf);               // 0x0084AFE0
bool IsFloatFourCC(const DDSPixelFormat *ddspf);            // 0x0084B020
bool IsL8(const DDSPixelFormat *ddspf);                     // 0x0084B040
bool IsCubeMap(const unsigned int *caps);         // 0x0084B070
bool IsVolume(const DDSFileHeader *ddsHeader); // 0x0084B0C0
const DDSFormat *GetFormatInfo(const DDSPixelFormat *pixelFormat);  // 0x0084B0E0
} // namespace DDS
} // namespace TexManager
