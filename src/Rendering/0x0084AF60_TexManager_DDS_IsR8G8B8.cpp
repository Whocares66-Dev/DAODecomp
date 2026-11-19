// Candidate for 0x0084AF60 TexManager::DDS::IsR8G8B8.

namespace TexManager {
struct DDS {
    static bool IsR8G8B8(const void* ddspf);
};
}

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
