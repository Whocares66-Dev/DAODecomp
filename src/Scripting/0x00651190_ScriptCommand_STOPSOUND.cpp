#include <windows.h>

namespace std {
class wstring {
public:
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    int size;
    int res;
    int pad;
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class SoundManager {
public:
    static SoundManager* __cdecl Get();
    void StopByPath(std::wstring* path);
};

class ScriptCommand {
public:
    int STOPSOUND(int, int);
};

// FUNCTION: 0x00651190
int ScriptCommand::STOPSOUND(int, int)
{
    std::wstring path;
    if (g_pVirtualMachine->StackPopString(&path) == 0)
        return -639;
    SoundManager::Get()->StopByPath(&path);
    return 0;
}
