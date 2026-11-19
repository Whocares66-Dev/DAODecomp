#include <windows.h>

extern "C" unsigned long __cdecl _wcstoul(const wchar_t* s, wchar_t** end, int base);

class String {
public:
    int unk0;
    int buf[4];           // +4: inline wide buffer (16 bytes)
    int length;           // +0x14
    unsigned capacity;    // +0x18
    __forceinline wchar_t* c_str() {
        return capacity >= 8 ? *(wchar_t**)&buf : (wchar_t*)&buf;
    }
    int WideToLong();
};

// FUNCTION: 0x004C0990
int String::WideToLong()
{
    wchar_t* end = c_str() + length;
    return (int)_wcstoul(c_str(), &end, 0);
}
