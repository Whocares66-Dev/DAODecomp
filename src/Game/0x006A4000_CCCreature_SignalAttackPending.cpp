#include "SmartData/Attribute.h"
// Candidate for 0x006A4000 CCCreature::SignalAttackPending.

class CDataArrays {
public:
    char pad0[0x20];
    void SetInteger(int index, int value);
    void SetObject(int index, void* obj);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk20;
    void* unk24;
    char pad1[0x50 - 0x28];
};



class CCObject {
public:
    int objPad;
    void RunEventScript(CScriptEvent*& ev);
};

class CCCreature : public CCObject {
public:
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    void SignalAttackPending(void* param);
};

// FUNCTION: 0x006A4000
void CCCreature::SignalAttackPending(void* param)
{
    void* attr = attr4.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->unk24 = attr;
    ev->unk20 = 0x23;
    ev->SetInteger(0, 1);
    ev->SetInteger(1, 1);
    ev->SetObject(0, attr);
    ev->SetObject(1, param);
    RunEventScript(ev);
}
