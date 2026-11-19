// Candidate for 0x0084B020 TexManager::DDS::IsFloatFourCC.

namespace TexManager {
struct DDS {
    static bool IsFloatFourCC(const void* ddspf);
};
}

// FUNCTION: 0x0084B020
bool __cdecl TexManager::DDS::IsFloatFourCC(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && (p[8] & 0x71) != 0)
        return true;
    return false;
}
