#include <windows.h>

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class SoundManager {
public:
    static void* Get();
};

class ScriptCommand {
public:
    int PlayOrStopMusic(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065CFD0
int ScriptCommand::PlayOrStopMusic(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    SoundManager::Get();
    return 0;
}
