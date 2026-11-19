// Candidate for 0x005D6C40 CClientExoApp::RaiseModulePresave.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute field_0x4;
};

class CCreature {
public:
    char pad0[4];
    SmartData::Attribute attr4;
};

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[0x20];
    unsigned int unk20;
    unsigned int unk24;
    char pad1[0x50 - 0x28];
};

class CCPlayer {
public:
    char pad0[0x60];
    int playerId;
    CCreature* GetControlledCreature();
};

class AIMaster {
public:
    void DeliverNow(int playerId, unsigned int value, int n, CScriptEvent* ev);
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    char pad1[0x1ac - 0xd4];
    AIMaster* aiMaster;

    CCModule* GetModule();
    void RaiseModulePresave();
};

// FUNCTION: 0x005D6C40
void CClientExoApp::RaiseModulePresave()
{
    CCreature* creature = player->GetControlledCreature();
    if (creature != 0) {
        CScriptEvent* ev = new CScriptEvent();
        ev->unk20 = 0x3e;
        ev->unk24 = creature->attr4.Get();
        if (aiMaster != 0) {
            if (GetModule() != 0) {
                CCModule* m = GetModule();
                aiMaster->DeliverNow(player->playerId, m->field_0x4.Get(), 10, ev);
            }
        }
    }
}
