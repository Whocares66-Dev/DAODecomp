#include "SmartData/Attribute.h"
#include "ClientScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "CClientExoApp.h"
#include "GameMode.h"





class Orders {
public:
    void Talk(int creatureId, int targetId, ECBase::ECString* text);
};


typedef SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> SmartAttribute;



class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;
    char pad1[0xac - 0x78];
    Orders* orders;
};


extern CClientExoApp* g_clientExoApp;
void* GetControlledCreature();



// FUNCTION: 0x006D8810
int ClientScriptCommand::PERFORMDIALOG(int commandId, int argumentCount)
{
    void* obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    ECBase::ECString text;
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
