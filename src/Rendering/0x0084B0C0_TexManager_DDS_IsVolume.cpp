// Candidate for 0x0084B0C0 TexManager::DDS::IsVolume.

namespace TexManager {
struct DDS {
    static bool IsVolume(const unsigned char* ddsHeader);
};
}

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
