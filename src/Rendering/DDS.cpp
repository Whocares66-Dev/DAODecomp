
namespace TexManager {
namespace DDS {
bool IsDXT1(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsDXT3(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsDXT5(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsATI2(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsCompressedFormatId(unsigned int formatId);
}
}

namespace TexManager {
namespace DDS {
bool IsA8R8G8B8(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsR8G8B8(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsX8R8G8B8(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsA4R4G4B4(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsFloatFourCC(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsL8(const void* ddspf);
}
}

namespace TexManager {
namespace DDS {
bool IsCubeMap(const unsigned int* caps);
}
}

namespace TexManager {
namespace DDS {
bool IsVolume(const unsigned char* ddsHeader);
}
}

// From src/Rendering/0x0084AE70_TexManager_DDS_IsDXT1.cpp
// FUNCTION: 0x0084AE70
bool __cdecl TexManager::DDS::IsDXT1(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const int*)(p + 8) == 0x31545844)
        return true;
    return false;
}

// From src/Rendering/0x0084AE90_TexManager_DDS_IsDXT3.cpp
// FUNCTION: 0x0084AE90
bool __cdecl TexManager::DDS::IsDXT3(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const unsigned int*)(p + 8) == 0x33545844)
        return true;
    return false;
}

// From src/Rendering/0x0084AEB0_TexManager_DDS_IsDXT5.cpp
// FUNCTION: 0x0084AEB0
bool __cdecl TexManager::DDS::IsDXT5(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const int*)(p + 8) == 0x35545844)
        return true;
    return false;
}

// From src/Rendering/0x0084AED0_TexManager_DDS_IsATI2.cpp
// FUNCTION: 0x0084AED0
bool __cdecl TexManager::DDS::IsATI2(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const int*)(p + 8) == 0x32495441)
        return true;
    return false;
}

// From src/Rendering/0x0084AEF0_TexManager_DDS_IsCompressedFormatId.cpp
// FUNCTION: 0x0084AEF0
bool __cdecl TexManager::DDS::IsCompressedFormatId(unsigned int formatId)
{
    if (formatId == 0 || formatId == 1 || formatId == 2 || formatId == 9)
        return true;
    return false;
}

// From src/Rendering/0x0084AF10_TexManager_DDS_IsA8R8G8B8.cpp
// FUNCTION: 0x0084AF10
bool __cdecl TexManager::DDS::IsA8R8G8B8(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((*(const unsigned int*)(p + 4) & 0x40) != 0 && (*(const unsigned int*)(p + 4) & 1) != 0 &&
        *(const int*)(p + 0xc) == 0x20 &&
        *(const int*)(p + 0x10) == 0xff0000 &&
        *(const int*)(p + 0x14) == 0xff00 &&
        *(const int*)(p + 0x18) == 0xff &&
        *(const int*)(p + 0x1c) == (int)0xff000000)
        return true;
    return false;
}

// From src/Rendering/0x0084AF60_TexManager_DDS_IsR8G8B8.cpp
// FUNCTION: 0x0084AF60
bool __cdecl TexManager::DDS::IsR8G8B8(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((*(const unsigned int*)(p + 4) & 0x40) != 0 && (*(const unsigned int*)(p + 4) & 1) == 0 &&
        *(const int*)(p + 0xc) == 0x18 && *(const int*)(p + 0x10) == 0xff0000 &&
        *(const int*)(p + 0x14) == 0xff00 && *(const int*)(p + 0x18) == 0xff)
        return true;
    return false;
}

// From src/Rendering/0x0084AFA0_TexManager_DDS_IsX8R8G8B8.cpp
// FUNCTION: 0x0084AFA0
bool __cdecl TexManager::DDS::IsX8R8G8B8(const void* ddspf)
{
    const unsigned int* p = (const unsigned int*)ddspf;
    if ((p[1] & 0x40) != 0 && (p[1] & 1) == 0 &&
        p[3] == 0x20 &&
        p[4] == 0xff0000 &&
        p[5] == 0xff00 &&
        p[6] == 0xff)
        return true;
    return false;
}

// From src/Rendering/0x0084AFE0_TexManager_DDS_IsA4R4G4B4.cpp
// FUNCTION: 0x0084AFE0
bool __cdecl TexManager::DDS::IsA4R4G4B4(const void* ddspf)
{
    const unsigned int* p = (const unsigned int*)ddspf;
    if ((p[1] & 0x40) != 0 && (p[1] & 1) != 0 &&
        p[3] == 0x10 &&
        p[4] == 0xf00 &&
        p[5] == 0xf0 &&
        p[6] == 0xf &&
        p[7] == 0xf000)
        return true;
    return false;
}

// From src/Rendering/0x0084B020_TexManager_DDS_IsFloatFourCC.cpp
// FUNCTION: 0x0084B020
bool __cdecl TexManager::DDS::IsFloatFourCC(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && (p[8] & 0x71) != 0)
        return true;
    return false;
}

// From src/Rendering/0x0084B040_TexManager_DDS_IsL8.cpp
// FUNCTION: 0x0084B040
bool __cdecl TexManager::DDS::IsL8(const void* ddspf)
{
    const int* p = (const int*)ddspf;
    if (p[3] == 8 && p[4] == 0xff && p[5] == 0 && p[6] == 0)
        return true;
    return false;
}

// From src/Rendering/0x0084B070_TexManager_DDS_IsCubeMap.cpp
// FUNCTION: 0x0084B070
bool __cdecl TexManager::DDS::IsCubeMap(const unsigned int* caps)
{
    if ((caps[0] & 8) != 0)
    {
        unsigned int f = caps[1];
        if ((f & 0x200) != 0 && (f & 0x400) != 0 && (f & 0x800) != 0 && (f & 0x1000) != 0 &&
            (f & 0x2000) != 0 && (f & 0x4000) != 0 && (f & 0x8000) != 0)
            return true;
    }
    return false;
}

// From src/Rendering/0x0084B0C0_TexManager_DDS_IsVolume.cpp
// FUNCTION: 0x0084B0C0
bool __cdecl TexManager::DDS::IsVolume(const unsigned char* ddsHeader)
{
    const unsigned int* p = (const unsigned int*)ddsHeader;
    if ((p[0x70 / 4] & 0x200000) != 0 && p[0x18 / 4] > 0) {
        if (p[0x18 / 4] == 1)
            return false;
        return true;
    }
    return false;
}
