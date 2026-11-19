// Candidate for 0x0084AFE0 TexManager::DDS::IsA4R4G4B4.

namespace TexManager {
struct DDS {
    static bool IsA4R4G4B4(const void* ddspf);
};
}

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
