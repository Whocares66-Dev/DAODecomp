#include <windows.h>

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class GameMode {
public:
    char pad0[0x5c];
    int modeNumber;
};

class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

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
    int ISINDIALOG(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4CE0
int ClientScriptCommand::ISINDIALOG(int commandId, int argumentCount)
{
    int inDialog = 0;
    GameModeController* ctl = g_clientExoApp->gameModeController;
    if (ctl != 0) {
        GameMode* mode = ctl->currentModeObject;
        if (mode != 0 && mode->modeNumber == 4)
            inDialog = 1;
    }
    int r = g_VirtualMachine->StackPushInteger(inDialog);
    return r != 0 ? 0 : -0x27e;
}
