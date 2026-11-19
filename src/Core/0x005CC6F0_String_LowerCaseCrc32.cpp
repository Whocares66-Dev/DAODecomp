// Candidate for 0x005CC6F0 String::LowerCaseCrc32.
#include <windows.h>

namespace std {
    class wstring {
    public:
        int pad[7];
        ~wstring();
    };
}

unsigned int __cdecl Crc32Wide(void* data, int length);

class String {
public:
    std::wstring ToLowerAscii();
    unsigned int LowerCaseCrc32();
};

static __forceinline unsigned int LowerCrcOf(const std::wstring& s)
{
    void* data;
    int len = s.pad[5];   // size at +0x14
    if ((unsigned int)s.pad[6] >= 8) {   // capacity at +0x18
        data = *(void**)((char*)&s + 4);
    } else {
        data = (char*)&s + 4;
    }
    return Crc32Wide(data, len);
}

// FUNCTION: 0x005CC6F0
unsigned int String::LowerCaseCrc32()
{
    return LowerCrcOf(ToLowerAscii());
}
