// Candidate for 0x006FC480 ArmyControl::HandleMessage_UsePlotActionMessage.
#include <windows.h>
#include "ECBase/ECDynArray.h"
#include "AIMaster.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

class ArmyInfo;
class CScriptEvent;
class AIMaster;
class CClientExoApp;

namespace SmartData {
class Attribute {
public:
    int Get();
    void* GetAddress_0xC();  // folded stub: returns the stored value's address (this + 0xC)
};
}

struct ArmyInfo {
    int pad0[0x5c / 4];
    SmartData::Attribute attr5c;
};

struct PlotActionMessage {
    int unk0;
    unsigned index;
};

class CDataArrays {
public:
    int unk00[8];
    int unk20;
    int unk24;
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk28[10];
};



class CClientExoApp {
public:
    void* GetControlledCreature();
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class Creature {
public:
    int pad0;
    SmartData::Attribute attr4;
    int pad1[0x24c / 4];
    unsigned unk254;
};

class ArmyControl {
public:
    bool HandleMessage_UsePlotActionMessage(PlotActionMessage* msg);
    int pad0[0x68 / 4];
    SmartData::Attribute armies;  // SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, ...>
};

// FUNCTION: 0x006FC480
bool ArmyControl::HandleMessage_UsePlotActionMessage(PlotActionMessage* msg)
{
    Creature* creature = (Creature*)g_clientExoApp->GetControlledCreature();
    if (creature != 0) {
        ArmyInfo* info = (*(ECBase::ECDynArray<ArmyInfo*>*)armies.GetAddress_0xC())[msg->index];
        if (info != 0) {
            int v = info->attr5c.Get();
            unsigned cnt = creature->unk254;
            CScriptEvent* ev = new CScriptEvent();
            ev->unk24 = creature->attr4.Get();
            ev->SetInteger(0, v);
            ev->unk20 = 0x44;
            g_clientExoApp->aiMaster->DeliverNow(cnt, cnt, 10, ev);
        }
    }
    return true;
}
