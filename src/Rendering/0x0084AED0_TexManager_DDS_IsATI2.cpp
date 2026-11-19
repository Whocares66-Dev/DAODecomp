// Candidate for 0x0084AED0 TexManager::DDS::IsATI2.

namespace TexManager {
struct DDS {
    static bool IsATI2(const void* ddspf);
};
}

// FUNCTION: 0x0084AED0
bool __cdecl TexManager::DDS::IsATI2(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((p[4] & 4) != 0 && *(const int*)(p + 8) == 0x32495441)
        return true;
    return false;
}
