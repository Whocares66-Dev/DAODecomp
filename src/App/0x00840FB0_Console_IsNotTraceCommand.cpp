#define throw(...)
#pragma optimize("g",off)
#include "ECBase/ECString.h"
#pragma optimize("g",on)
#undef throw
#pragma strict_gs_check(on)

__forceinline unsigned TraceSize(const std::wstring& s) { return s._Mysize; }
__forceinline const wchar_t& TraceChar(const std::wstring& s, unsigned i) {
    if (!(i <= s._Mysize)) _invalid_parameter_noinfo();
    return (s._Myres >= 8 ? s.heap : s.buffer)[i];
}
namespace Console {
class Console {
public:
    static bool __stdcall IsNotTraceCommand(const std::wstring& text);
};
}

// FUNCTION: 0x00840FB0
bool __stdcall Console::Console::IsNotTraceCommand(const std::wstring& text)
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
        std::wstring s = text.substr(0, 5);
        if (((ECBase::ECString*)&s)->operator==(L"trace"))
            return false;
    }
    return true;
}
