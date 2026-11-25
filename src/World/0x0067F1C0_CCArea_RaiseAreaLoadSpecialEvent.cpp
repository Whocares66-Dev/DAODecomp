#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
// Candidate for 0x0067F1C0 CCArea::RaiseAreaLoadSpecialEvent.

#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)



class CCreature {
public:
    int pad0[1];
    char attrBase[0x40];
};



class CCPlayer {
public:
    char pad0[0x60];
    int unk60;
    CCreature* GetControlledCreature();
};

class CClientExoApp {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    void HandleEvent(int type, int a2, void** p, int a4, int a5);
    void RaiseAreaLoadSpecialEvent(void* player, bool saved);
};

// FUNCTION: 0x0067F1C0
void CCArea::RaiseAreaLoadSpecialEvent(void* player, bool saved)
{
    int time;
    if (player != 0) {
        CCPlayer* pl = (CCPlayer*)player;
        EC::WorldTimer* wt = g_clientExoApp->worldTimer;
        wt->WorldTime(&time, (unsigned int*)&player);
        CScriptEvent* p = new CScriptEvent();
        CCreature* c = pl->GetControlledCreature();
        ((int*)p)[8] = (saved != false) + 0x28;
        if (c != 0) {
            SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)c + 4);
            ((void**)p)[9] = a->Get();
        }
        HandleEvent(10, pl->unk60, (void**)p, time, (int)player);
    }
}
