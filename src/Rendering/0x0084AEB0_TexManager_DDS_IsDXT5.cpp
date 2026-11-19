// Candidate for 0x0084AEB0 TexManager::DDS::IsDXT5.

namespace TexManager {
struct DDS {
    static bool IsDXT5(const void* ddspf);
};
}

// FUNCTION: 0x0084AEB0
bool __cdecl TexManager::DDS::IsDXT5(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const int*)(p + 8) == 0x35545844)
        return true;
    return false;
}
