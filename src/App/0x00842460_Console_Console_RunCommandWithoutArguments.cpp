// ConsoleFunc carries its own legacy string declaration; isolate it from the STL.
#define std ConsoleFuncStd
#include "Console/ConsoleFunc.h"
#undef std
#include "Console/IConsole.h"
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>
#pragma push_macro("throw")
// Keep the legacy out-of-line destructor opaque to exception-state optimization.
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"
#undef throw

class StringAssignment {
public:
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

class String {
public:
    std::wstring text;
    std::wstring ToLowerAscii() const;
};

namespace std {
template<class K, class V> class map {
public:
    V& FUN_006003E0(const K& key);
};
}

namespace Console {
class Console : public IConsole {
public:
    std::map<std::wstring, ConsoleFunc*> Console_data;
    static float s_lineDuration;
    static ECBase::ECString s_result;
    const std::wstring& ExpandNestedCommands(const ECBase::ECString& text);
    const std::wstring& RunCommandWithoutArguments(const ECBase::ECString& line, bool quiet);
};
}

__forceinline unsigned consumeWord(const std::wstring& text, unsigned& cursor)
{
    unsigned old = cursor;
    cursor += ((ECBase::ECString&)text).FUN_004C1090((void*)L" \t\n", cursor) - old;
    return old;
}

#pragma strict_gs_check(on)
#pragma inline_depth(0)
// FUNCTION: 0x00842460
const std::wstring& Console::Console::RunCommandWithoutArguments(const ECBase::ECString& line, bool quiet)
{
    if (line._Mysize == 0) {
        s_result.Assign(L"");
    } else {
        std::wstring work(ExpandNestedCommands(line));
        unsigned cursor = ((ECBase::ECString&)work).FUN_004C10C0((void*)L" \t\n", 0);
        unsigned pos = cursor;
        cursor += ((ECBase::ECString&)work).FUN_004C1090((void*)L" \t\n", cursor) - pos;
        unsigned len = cursor - pos;
        std::wstring name(((const std::wstring&)work).substr(pos, len));
        ConsoleFunc* command = Console_data.FUN_006003E0(((const String&)name).ToLowerAscii());
        if (command == 0) {
            s_result.Assign(L"");
        } else {
            ((StringAssignment&)s_result).FUN_004C2AB0(*(const std::wstring*)command->ExecuteNoArguments());
            if (!quiet) {
                typedef void (__thiscall *PrintFunction)(IConsole*, const std::wstring&, int, bool, float);
                ((PrintFunction)(*(void***)this)[12])(this, ((std::wstring&)s_result), 1, false, s_lineDuration);
            }
        }
    }
    return ((std::wstring&)s_result);
}
