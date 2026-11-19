#include <windows.h>

class CVirtualMachine {
public:
    int StackPeekString(void** outString, int depth);
    int StackPopCells(int count);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    static bool ReturnFalse();
};

class EngineServices {
public:
    static void* Get();
    static void* GetLog();
};

class ECLog {
public:
    static void LogNoFlush(void* log, const wchar_t* file, int line, int level, const wchar_t* fmt, ...);
};

class ScriptCommand {
public:
    int PRINTTOLOG(int, int);
};

// FUNCTION: 0x00668820
int ScriptCommand::PRINTTOLOG(int, int)
{
    void* s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return -639;
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            unsigned* p = (unsigned*)s;
            unsigned text;
            if (p[6] >= 8u)
                text = p[1];
            else
                text = (unsigned)s + 4;
            ECLog::LogNoFlush(EngineServices::GetLog(), L".\\svmachinecommands.cpp", 0x1025, 0x14, L"%ls", text);
        }
    }
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}
