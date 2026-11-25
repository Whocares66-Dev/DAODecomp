#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
// Candidate for 0x0070D8D0 GameModeExplore::DeliverTargetEvent.





class CDataArrays {
public:
    int pad0[8];
    void SetObject(int index, int value);
    void SetVector(int index, void* value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk20;
    void* unk24;
    int unk28;
    ECBase::ECString unk2C;
    int pad48[2];
};

class AIMaster {
public:
    void DeliverNow(int a, int b, int c, CScriptEvent* d);
};

class ClientExoApp {
public:
    int pad0[0x1ac / 4];
    AIMaster* unk1AC;
};
extern ClientExoApp* g_clientExoApp;

void* GetControlledCreature();

// keeps its own GameModeExplore: C2065 'pad68' : undeclared identifier
class GameModeExplore {
public:
    int pad0[0x58 / 4];
    int unk58;
    int modeNumber;
    int unk60;
    int positionBlendFlag;
    int pad68[5];
    int lastAxisY;
    void DeliverTargetEvent(int targetId, void* point);
};

// FUNCTION: 0x0070D8D0
void GameModeExplore::DeliverTargetEvent(int targetId, void* point)
{
    void* creature = GetControlledCreature();
    CScriptEvent* evt = new CScriptEvent();
    void* attr = ((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 4))->Get();
    evt->unk24 = attr;
    evt->unk20 = modeNumber;
    evt->SetObject(0, targetId);
    evt->SetVector(0, point);
    if (lastAxisY != 0) {
        evt->unk2C = *(ECBase::ECString*)&pad68[0];
    }
    g_clientExoApp->unk1AC->DeliverNow(unk60, positionBlendFlag, 10, evt);
}
