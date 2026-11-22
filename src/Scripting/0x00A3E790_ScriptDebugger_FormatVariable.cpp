#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>

// VC8 emitted unwind-state updates around the two temporary string destructors.
#pragma push_macro("throw")
#define throw() __pragma(pop_macro("throw"))
#pragma optimize("", off)
#include "ECBase/ECString.h"
#pragma optimize("", on)
static __forceinline const wchar_t* WideChars(const std::wstring& text)
{
    return text._Myres >= 8 ? text.heap : text.buffer;
}

#pragma strict_gs_check(on)
class ScriptDebugger {
public:
    std::wstring FormatVariable(int slot, const std::wstring& name, const std::wstring& type);
    std::wstring FormatValue(int slot, const std::wstring& type);
    std::wstring GetTypeName(const std::wstring& type);
};
// FUNCTION: 0x00A3E790
std::wstring ScriptDebugger::FormatVariable(int slot, const std::wstring& name, const std::wstring& type)
{
    std::wstring result;
    ECBase::ECString::Format(&result, (unsigned short*)L"%s %s = %s", WideChars(GetTypeName(type)), WideChars(name), WideChars(FormatValue(slot, type)));
    return result;
}
