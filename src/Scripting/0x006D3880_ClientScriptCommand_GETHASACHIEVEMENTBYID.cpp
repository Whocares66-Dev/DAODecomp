#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class OnlineFeatures {
public:
    unsigned char HasAchievementByIndex(unsigned int index);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETHASACHIEVEMENTBYID(int id, int nArgs);
};

// FUNCTION: 0x006D3880
int ClientScriptCommand::GETHASACHIEVEMENTBYID(int id, int nArgs)
{
    unsigned char value = 0;
    std::wstring s;
    int arg;
    if (g_VirtualMachine->StackPopInteger(&arg) == 0)
        return -0x27f;
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(arg) != 0)
            value = 1;
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}
