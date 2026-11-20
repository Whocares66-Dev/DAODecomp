#include <wchar.h>
namespace std { class wstring { public: int compare(unsigned, unsigned, const wchar_t*, unsigned); }; }
namespace ECBase { class ECString { public: int unk0; void* data4; int unk8, unkC, unk10, unk14; unsigned capacity18; static const wchar_t s_emptyChars[]; bool operator==(const wchar_t* text); }; }
// FUNCTION: 0x004C0E10
bool ECBase::ECString::operator==(const wchar_t* text) {
    if (!text) text = s_emptyChars;
    return ((std::wstring*)this)->compare(0, unk14, text, wcslen(text)) == 0;
}
