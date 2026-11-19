// Candidate for 0x0084AFA0 TexManager::DDS::IsX8R8G8B8.

namespace TexManager {
struct DDS {
    static bool IsX8R8G8B8(const void* ddspf);
};
}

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
