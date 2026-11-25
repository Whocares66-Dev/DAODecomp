#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"



class CClientExoApp {
public:
    void* GetItemPossessorById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065CBA0
int ScriptCommand::GETITEMPOSSESSEDBY(int, int)
{
    int id = -1;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int result = -1;
    if (selfValid == 1)
    {
        ItemPossessor* p = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(id);
        if (p != 0)
        {
            void* r = p->FindItemByTag(&s);
            if (r != 0)
            {
                SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)r + 4);
                result = (int)a->Get();
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    return 0;
}
