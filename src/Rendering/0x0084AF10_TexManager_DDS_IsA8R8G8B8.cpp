// Candidate for 0x0084AF10 TexManager::DDS::IsA8R8G8B8.

namespace TexManager {
struct DDS {
    static bool IsA8R8G8B8(const void* ddspf);
};
}

// FUNCTION: 0x0084AF10
bool __cdecl TexManager::DDS::IsA8R8G8B8(const void* ddspf)
{
    const unsigned char* p = (const unsigned char*)ddspf;
    if ((*(const unsigned int*)(p + 4) & 0x40) != 0 && (*(const unsigned int*)(p + 4) & 1) != 0 &&
        *(const int*)(p + 0xc) == 0x20 &&
        *(const int*)(p + 0x10) == 0xff0000 &&
        *(const int*)(p + 0x14) == 0xff00 &&
        *(const int*)(p + 0x18) == 0xff &&
        *(const int*)(p + 0x1c) == (int)0xff000000)
        return true;
    return false;
}
