#include <string.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxWString {
public:
    wchar_t* unk0;
    unsigned int unk4;
    static wchar_t* __cdecl WidenChars(wchar_t*, const char*, unsigned int);
    FxWString(const char* ansi);
};
// FUNCTION: 0x0084C6A0
FxWString::FxWString(const char* ansi) {
    unsigned int n = strlen(ansi);
    unk4 = (n + 1) * 2;
    unk0 = (wchar_t*)FxAlloc(unk4);
    WidenChars(unk0, ansi, n);
    unk0[n] = 0;
}
} }
