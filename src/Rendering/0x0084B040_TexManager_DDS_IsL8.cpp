// Candidate for 0x0084B040 TexManager::DDS::IsL8.

namespace TexManager {
struct DDS {
    static bool IsL8(const void* ddspf);
};
}

// FUNCTION: 0x0084B040
bool __cdecl TexManager::DDS::IsL8(const void* ddspf)
{
    const int* p = (const int*)ddspf;
    if (p[3] == 8 && p[4] == 0xff && p[5] == 0 && p[6] == 0)
        return true;
    return false;
}
