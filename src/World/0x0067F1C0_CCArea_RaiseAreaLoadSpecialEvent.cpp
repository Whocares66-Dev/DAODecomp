// Candidate for 0x0067F1C0 CCArea::RaiseAreaLoadSpecialEvent.

void* operator_new(unsigned int size);

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace EC {
class WorldTimer {
public:
    void WorldTime(unsigned int* out, void* p);
};
}

class CCreature {
public:
    int pad0[1];
    char attrBase[0x40];
};

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[0x50];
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
    void EventHandler(int type, int a2, void** p, int a4, int a5);
    void RaiseAreaLoadSpecialEvent(void* player, bool saved);
};

// FUNCTION: 0x0067F1C0
void CCArea::RaiseAreaLoadSpecialEvent(void* player, bool saved)
{
    unsigned int time;
    if (player != 0) {
        CCPlayer* pl = (CCPlayer*)player;
        EC::WorldTimer* wt = g_clientExoApp->worldTimer;
        wt->WorldTime(&time, &player);
        CScriptEvent* p = new CScriptEvent();
        CCreature* c = pl->GetControlledCreature();
        ((int*)p)[8] = (saved != false) + 0x28;
        if (c != 0) {
            SmartData::Attribute* a = (SmartData::Attribute*)((char*)c + 4);
            ((void**)p)[9] = a->Get();
        }
        EventHandler(10, pl->unk60, (void**)p, time, (int)player);
    }
}
