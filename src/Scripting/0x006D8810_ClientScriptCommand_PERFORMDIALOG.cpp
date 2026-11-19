#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopString(std::wstring* out);
};

class Orders {
public:
    void Talk(int creatureId, int targetId, std::wstring* text);
};

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}
typedef SmartData::Attribute SmartAttribute;

class GameMode {
public:
    char pad[0x74];
};

class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;
    char pad1[0xac - 0x78];
    Orders* orders;
};

class CClientExoApp {
public:
    char pad[0x114];
    GameModeController* gameModeController;
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;
void* GetControlledCreature();

class ClientScriptCommand {
public:
    int PERFORMDIALOG(int commandId, int argumentCount);
};

// FUNCTION: 0x006D8810
int ClientScriptCommand::PERFORMDIALOG(int commandId, int argumentCount)
{
    void* obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    std::wstring text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return -0x27f;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0 && gmc->currentModeObject != 0) {
        void* creature = GetControlledCreature();
        if (creature != 0) {
            SmartAttribute* attr = (SmartAttribute*)((char*)creature + 4);
            int v = (int)attr->Get();
            Orders* o = gmc->orders;
            o->Talk(v, (int)obj, &text);
        }
    }
    return 0;
}
