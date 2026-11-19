namespace TexManager {
struct DDS {
    static bool IsDXT1(const void* ddspf);
    static bool IsDXT3(const void* ddspf);
    static bool IsDXT5(const void* ddspf);
    static bool IsATI2(const void* ddspf);
    static bool IsA8R8G8B8(const void* ddspf);
    static bool IsR8G8B8(const void* ddspf);
    static bool IsX8R8G8B8(const void* ddspf);
    static bool IsA4R4G4B4(const void* ddspf);
    static bool IsFloatFourCC(const void* ddspf);
    static bool IsL8(const void* ddspf);
    static unsigned int* GetFormatInfo(const void* header);
};
}

extern unsigned int DAT_00b2b3e0;

namespace TexManager {
__declspec(noinline) bool __cdecl DDS::IsDXT1(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const int*)(p + 8) == 0x31545844)
        return true;
    return false;
}
__declspec(noinline) bool __cdecl DDS::IsDXT3(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const unsigned int*)(p + 8) == 0x33545844)
        return true;
    return false;
}
__declspec(noinline) bool __cdecl DDS::IsDXT5(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 1; }
__declspec(noinline) bool __cdecl DDS::IsATI2(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 2; }
__declspec(noinline) bool __cdecl DDS::IsA8R8G8B8(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 3; }
__declspec(noinline) bool __cdecl DDS::IsR8G8B8(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 4; }
__declspec(noinline) bool __cdecl DDS::IsX8R8G8B8(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 5; }
__declspec(noinline) bool __cdecl DDS::IsA4R4G4B4(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 6; }
__declspec(noinline) bool __cdecl DDS::IsFloatFourCC(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 7; }
__declspec(noinline) bool __cdecl DDS::IsL8(const void* ddspf) { const unsigned char* p = (const unsigned char*)ddspf; return p[8] == 8; }
}

// FUNCTION: 0x0084B0E0
namespace TexManager {
unsigned int* __cdecl DDS::GetFormatInfo(const void* pixelFormat)
{
    if (IsDXT1(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0;
    }
    if (IsDXT3(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 5;
    }
    if (IsDXT5(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 10;
    }
    if (IsATI2(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 15;
    }
    if (IsA8R8G8B8(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 20;
    }
    if (IsR8G8B8(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 25;
    }
    if (IsX8R8G8B8(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 30;
    }
    if (IsA4R4G4B4(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 35;
    }
    if (IsFloatFourCC(pixelFormat)) {
        return (unsigned int*)&DAT_00b2b3e0 + 40;
    }
    unsigned int mask = IsL8(pixelFormat) ? 0xffffffffu : 0u;
    return (unsigned int*)(mask & (unsigned int)((unsigned int*)&DAT_00b2b3e0 + 45));
}
}
