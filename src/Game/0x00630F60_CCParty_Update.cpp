#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include <windows.h>
#include "CKeyboardLCD.h"  // verified class header (tools/adopt.py)





class AIMaster {
public:
    void DeliverNow(unsigned int a, unsigned int b, int c, void* ev);
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
};

class PartyFollow {
public:
    void Update(void* party);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x11c];
    CKeyboardLCD keyboard;
    char pad1[0x1ac - 0x11c - sizeof(CKeyboardLCD)];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int GetActiveCount();
    void Update(float dt);
    char pad0[0x224];
    float followAccumulator;
    float sideFlipTimer;
    PartyFollow* partyFollow;
    char pad1[0x264 - 0x230];
    int* nonPartyFollowerFirst;
    int* nonPartyFollowerLast;
    char pad2[0x4a9 - 0x26c];
    unsigned char inventoryFullFlag;
    static float s_replanSeconds;
    __forceinline int NonPartyCount() {
        return this->nonPartyFollowerFirst == 0 ? 0 :
            ((int)this->nonPartyFollowerLast - (int)this->nonPartyFollowerFirst) >> 2;
    }
};


// FUNCTION: 0x00630F60
void CCParty::Update(float dt)
{
    float fVar2 = dt + this->followAccumulator;
    this->followAccumulator = fVar2;
    this->sideFlipTimer = this->sideFlipTimer + dt;
    if (fVar2 > 0.5f) {
        this->followAccumulator = 0.0f;
        int iVar3 = this->GetActiveCount();
        if (iVar3 > 1 || (unsigned)this->NonPartyCount() >= 1) {
            this->partyFollow->Update(this);
        }
        if (this->inventoryFullFlag != 0 &&
            (this->inventoryFullFlag = 0, g_clientExoApp != 0) &&
            g_clientExoApp->GetModule() != 0 &&
            g_clientExoApp->aiMaster != 0) {
            CCModule* m = g_clientExoApp->GetModule();
            unsigned int uVar5 = m->field_0x4.Get();
            CScriptEvent* ev = new CScriptEvent();
            ev->type = 0x55;
            ev->creator = uVar5;
            g_clientExoApp->aiMaster->DeliverNow(uVar5, uVar5, 10, ev);
        }
    }
    g_clientExoApp->keyboard.UpdateCharacterInfo(this, dt, 0);
}
