#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

class GameModeDialog {
public:
    unsigned char TakeReply(int reply);
    int unk00[0x5c / 4];
};

class GameMode {
public:
    int pad0[0x5c / 4];
    int modeNumber;
};

class GameModeDialogHolder {
public:
    char pad0[0x74];
    GameModeDialog* currentModeObject;
};

class GameModeController {
public:
    char pad0[0x74];
    GameModeDialog* currentModeObject;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int SENDDIALOGREPLY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4C70
int ClientScriptCommand::SENDDIALOGREPLY(int commandId, int argumentCount)
{
    int reply;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&reply) == 0)
        return -0x27f;
    GameModeDialog* dlg = g_clientExoApp->gameModeController->currentModeObject;
    if (*(int*)((char*)dlg + 0x5c) == 4) {
        result = dlg->TakeReply(reply);
    }
    int r = g_VirtualMachine->StackPushInteger(result);
    return r != 0 ? 0 : -0x27e;
}
