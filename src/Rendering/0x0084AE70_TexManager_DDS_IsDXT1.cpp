// Candidate for 0x0084AE70 TexManager::DDS::IsDXT1.

namespace TexManager {
struct DDS {
    static bool IsDXT1(const void* ddspf);
};
}

// FUNCTION: 0x0084AE70
bool __cdecl TexManager::DDS::IsDXT1(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const int*)(p + 8) == 0x31545844)
        return true;
    return false;
}
