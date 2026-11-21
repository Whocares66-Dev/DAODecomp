#include <windows.h>

namespace std {
class wstring {
public:
    int unk0;
    char data[16];

    int unk14;
    unsigned int capacity;
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPopObject(int* value);
};

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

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

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int LOGTRACE(int, int);
};

// FUNCTION: 0x006688A0
int ScriptCommand::LOGTRACE(int, int)
{

    std::wstring msg;
    int args[2];
    args[1] = 0;
    args[0] = -1;

    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return -639;

    if (g_pVirtualMachine->StackPopObject(&args[0]) == 0)
        return -639;
    std::wstring a;
    std::wstring b;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById(args[0]);
    if (go)
        go->vf6();
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get()) {
            const wchar_t* p = *(wchar_t**)&msg.data;
            if (msg.capacity < 8) p = (const wchar_t*)&msg.data;
            ECLog::LogNoFlush(EngineServices::GetLog(), L".\\svmachinecommands.cpp", 0x10e6, 0x14, L"%ls", p);
        }
    }
    return 0;
}






