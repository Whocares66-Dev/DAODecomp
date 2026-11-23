#include <string>
#include <map>
#include "ECBase/ECString.h"
#include "Console/ConsoleFunc.h"
#include "Console/IConsole.h"
#include <windows.h>

class String {
public:
    ECBase::ECString text;
    ECBase::ECString ToLowerAscii() const;
};

namespace Console {
class Console : public IConsole {
public:
    std::map<ECBase::ECString, ConsoleFunc*> Console_data;
    static float s_lineDuration;
    static ECBase::ECString s_result;
    const ECBase::ECString& ExpandNestedCommands(const ECBase::ECString& text);
    const ECBase::ECString& RunCommandWithoutArguments(const ECBase::ECString& line, bool quiet);
};
}

#pragma strict_gs_check(on)
// Inline the public empty() query while keeping the engine calls out of line.
#pragma inline_depth(1)
// FUNCTION: 0x00842460
const ECBase::ECString& Console::Console::RunCommandWithoutArguments(const ECBase::ECString& line, bool quiet)
{
    if (line.empty()) {
        s_result.Assign(L"");
    } else {
        ECBase::ECString work(ExpandNestedCommands(line));
        unsigned cursor = work.FUN_004C10C0((void*)L" \t\n", 0);
        unsigned pos = cursor;
        cursor += work.FUN_004C1090((void*)L" \t\n", cursor) - pos;
        unsigned len = cursor - pos;
        ECBase::ECString name(work.CheckedSubstring(pos, len));
        ConsoleFunc* command = Console_data[((const String&)name).ToLowerAscii()];
        if (command == 0) {
            s_result.Assign(L"");
        } else {
            s_result = *(const ECBase::ECString*)command->ExecuteNoArguments();
            if (!quiet) {
                typedef void (__thiscall *PrintFunction)(IConsole*, const ECBase::ECString&, int, bool, float);
                ((PrintFunction)(*(void***)this)[12])(this, s_result, 1, false, s_lineDuration);
            }
        }
    }
    return s_result;
}
