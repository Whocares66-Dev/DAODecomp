#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>

// VC8 emitted unwind-state updates around the two temporary string destructors.
#include "ECBase/ECString.h"
static __forceinline const wchar_t* WideChars(const ECBase::ECString& text)
{
    return text.c_str();
}

#pragma strict_gs_check(on)
class ScriptDebugger {
public:
    ECBase::ECString FormatVariable(int slot, const ECBase::ECString& name, const ECBase::ECString& type);
    ECBase::ECString FormatValue(int slot, const ECBase::ECString& type);
    ECBase::ECString GetTypeName(const ECBase::ECString& type);
};
// FUNCTION: 0x00A3E790
ECBase::ECString ScriptDebugger::FormatVariable(int slot, const ECBase::ECString& name, const ECBase::ECString& type)
{
    ECBase::ECString result;
    ECBase::ECString::Format(&result, (unsigned short*)L"%s %s = %s", WideChars(GetTypeName(type)), WideChars(name), WideChars(FormatValue(slot, type)));
    return result;
}
