// Candidate for 0x0084AE90 TexManager::DDS::IsDXT3.

namespace TexManager {
struct DDS {
    static bool IsDXT3(const void* ddspf);
};
}

// FUNCTION: 0x0084AE90
bool __cdecl TexManager::DDS::IsDXT3(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const unsigned int*)(p + 8) == 0x33545844)
        return true;
    return false;
}
