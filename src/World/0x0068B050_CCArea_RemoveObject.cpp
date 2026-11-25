#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include <windows.h>

extern bool DAT_00B59409;



class CCreature {
public:
#define V(x) virtual void vf##x();
    V(00) V(04) V(08) V(0C)
    virtual CCreature* vf10();
    V(14)
    virtual int vf18();
    V(1C) V(20) V(24) V(28) V(2C) V(30) V(34) V(38) V(3C)
    V(40) V(44) V(48) V(4C) V(50) V(54) V(58) V(5C) V(60) V(64) V(68) V(6C) V(70) V(74)
    V(78) V(7C) V(80) V(84) V(88) V(8C) V(90) V(94) V(98) V(9C) V(A0) V(A4) V(A8) V(AC)
    V(B0) V(B4) V(B8) V(BC) V(C0) V(C4) V(C8) V(CC) V(D0) V(D4) V(D8) V(DC) V(E0) V(E4)
    V(E8) V(EC) V(F0) V(F4) V(F8) V(FC) V(100) V(104) V(108) V(10C) V(110) V(114)
    V(118) V(11C) V(120) V(124) V(128) V(12C) V(130) V(134) V(138) V(13C) V(140) V(144)
    V(148) V(14C) V(150) V(154) V(158) V(15C) V(160) V(164) V(168) V(16C) V(170) V(174)
    V(178) V(17C) V(180) V(184) V(188) V(18C) V(190) V(194) V(198) V(19C) V(1A0) V(1A4)
    V(1A8) V(1AC) V(1B0) V(1B4) V(1B8) V(1BC) V(1C0) V(1C4) V(1C8) V(1CC)
    virtual int vf1D0();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
};
#undef V



class CCPlayer {
public:
    CCreature* GetControlledCreature();
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;
    CCPlayer* player;
    char pad1[0x1ac - 0xd4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    int pad0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    void RemoveFromObjectLists(unsigned int objectId);
    int IsEventTypeEnabled(int eventType);
    void SetCurrent(bool current);
    int RemoveObject(unsigned int param);
};

// FUNCTION: 0x0068B050
int CCArea::RemoveObject(unsigned int param)
{
    CCreature* obj;
    RemoveFromObjectLists(param);
    CGameObjectArray* arr = g_clientExoApp->stubObject;
    if (arr->GetGameObject(param, (int*)&obj) != DAT_00B59409 || obj == 0)
        return 1;
    CCreature* p = obj->vf10();
    if (obj->vf18() != 0) {
        if (p == 0)
            return 1;
        if (p->vf1D0() != 0)
            return 1;
    }
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0) {
        if (player->GetControlledCreature() != 0) {
            CCreature* c = player->GetControlledCreature();
            if (c->attr4.Get() == (int)param) {
                if (IsEventTypeEnabled(9) == 1) {
                    CScriptEvent* ev = new CScriptEvent();
                    ev->type = 9;
                    ev->creator = obj->attr4.Get();
                    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, param, attr4.Get(), 10, (int)ev);
                }
                SetCurrent(false);
            }
        }
    }
    return 1;
}
