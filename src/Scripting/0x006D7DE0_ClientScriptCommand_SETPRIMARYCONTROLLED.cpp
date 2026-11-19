#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
};

extern CVirtualMachine* g_VirtualMachine;

class CCParty {
public:
    unsigned char SetSelection(unsigned int id, unsigned char click, int arg);
};

class CCCreature {
public:
    virtual void vslot00();
    void ForScript_SetControllable(bool value);
private:
    char pad04[0x7f9 - 4];
public:
    bool controllable7f9;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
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
    int SETPRIMARYCONTROLLED(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7DE0
int ClientScriptCommand::SETPRIMARYCONTROLLED(int commandId, int argumentCount)
{
    void* obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        CCCreature* creature = g_clientExoApp->GetCreatureById((unsigned int)obj);
        creature->ForScript_SetControllable(true);
        if (creature != 0 && creature->controllable7f9) {
            int click = ((int (__thiscall*)(CCCreature*))((void**)*(void**)creature)[0x1d0 / 4])(creature);
            if (click == 0)
                party->SetSelection((unsigned int)obj, (unsigned char)click, 1);
        }
    }
    return 0;
}
