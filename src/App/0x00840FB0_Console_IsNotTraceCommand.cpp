#define throw(...)
#pragma optimize("g",off)
#include "ECBase/ECString.h"
#pragma optimize("g",on)
#undef throw

__forceinline unsigned TraceSize(const ECBase::ECString& s) { return s.size(); }
__forceinline const wchar_t& TraceChar(const ECBase::ECString& s, unsigned i) {
    if (!(i <= s.size())) _invalid_parameter_noinfo();
    return (s.c_str())[i];
}
namespace Console {
class Console {
public:
    static bool __stdcall IsNotTraceCommand(const ECBase::ECString& text);
};
}

// FUNCTION: 0x00840FB0
bool __stdcall Console::Console::IsNotTraceCommand(const ECBase::ECString& text)
{
    unsigned n = TraceSize(text);
    unsigned i = 0;
    wchar_t c = TraceChar(text, 0);
    while (i < n) {
        if (c != L' ' && c != L'\t' && c != L'\n')
            break;
        ++i;
        if (i <= TraceSize(text))
            c = TraceChar(text, i);
        else
            c = 0;
    }
    if (n >= 5) {
        ECBase::ECString s = text.CheckedSubstring(0, 5);
        if (s == L"trace")
            return false;
    }
    return true;
}
