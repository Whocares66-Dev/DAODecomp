#include <windows.h>

class EclipseGame {
public:
    static EclipseGame* Get();
    void RequestExit(int exitCode);
    void Shutdown();
};

class CClientExoApp {
public:
    void ReturnToStartMenu(int showCredits);
};

class CVirtualMachine {
public:
    char pad0[0x1758];
    unsigned char flag1758;
    int StackPopInteger(int* out);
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
    int EXIT(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4380
int ClientScriptCommand::EXIT(int commandId, int argumentCount)
{
    int local_8 = 0;
    int local_4 = 0;
    if (g_VirtualMachine->StackPopInteger(&local_8) == 0)
        return -0x27f;
    if (argumentCount > 1 && g_VirtualMachine->StackPopInteger(&local_4) == 0)
        return -0x27f;
    g_VirtualMachine->flag1758 = 0;
    if (local_8 != 0) {
        g_clientExoApp->ReturnToStartMenu(0);
        return 0;
    }
    EclipseGame::Get()->RequestExit(local_4);
    EclipseGame::Get()->Shutdown();
    return 0;
}
