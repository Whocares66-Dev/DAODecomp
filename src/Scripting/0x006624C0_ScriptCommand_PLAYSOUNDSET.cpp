#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreature;



class CCCreature {
public:
    void PlaySoundSet(int soundSet, float volume, bool flag);
};

class Inner {
public:
    char pad0[0x58];
    CCCreature* creature58;
    SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr5c;
};

class ObjHolder {
public:
    char pad0[0xbc];
    char flagBc;
    char pad1[3];
    Inner* inner0c0;
};

class GuiSystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual ObjHolder* vf60(int);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006624C0
int ScriptCommand::PLAYSOUNDSET(int, int argc)
{
    int soundSet = 0;
    ECBase::ECString s;
    float volume = 0.0;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&soundSet) == 0)
        return -639;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopFloat(&volume) == 0)
            return -639;
    }
    CCCreature* creature = g_clientExoApp->GetCreatureById(objId);
    if (creature != 0) {
        ObjHolder* h = g_clientExoApp->guiSystem->vf60(8);
        if (h != 0 && h->flagBc != 0) {
            Inner* in = h->inner0c0;
            if (in != 0) {
                CCCreature* p = in->attr5c.Get();
                if (p != 0 && creature == in->creature58)
                    creature = p;
            }
        }
        creature->PlaySoundSet(soundSet, volume, false);
    }
    return 0;
}
