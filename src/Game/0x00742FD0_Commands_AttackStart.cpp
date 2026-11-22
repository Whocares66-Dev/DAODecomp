class CCCreature;
class CCObject;
class CCommand;
class CDataArrays;

namespace SmartData {
class Attribute {
public:
    char* Get();
};
}

class CCItem {
public:
    char pad0[0x464];
    unsigned short unk464;
};

class SlotItemLocation {
public:
    CCItem* ItemIn(int a);
};

class CDataArrays {
public:
    int data[8];
    CDataArrays();
    CDataArrays(const CDataArrays& other);
    int GetObject(unsigned int index);
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
    void SetObject(unsigned int index, int value);
    void SetInteger(unsigned int index, int value);
    void SetFloat(unsigned int index, float value);
    void SetFlag(unsigned int index, int value);
};

class CCommand {
public:
    char pad0[2];
    unsigned char unk2;          // +2
    __forceinline CDataArrays* GetData() const { return data; }
    CDataArrays* data;     // +4
};

#include "CRules.h"
extern CRules* g_rules;

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* GetCreature();
    virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual float PersonalSpace();

    static float PersonalSpaces(int* a, int* b);
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

struct AttackState {
    int unk0;
    unsigned int targetId;   // +4
};

class CCCreature : public CCObject {
public:
    char pad0[0xbe0 - 4];
    SmartData::Attribute attr;   // +0xbe0
    char pad1[0xc60 - 0xbe4];
    AttackState* attack;         // +0xc60
    int HasRangedWeapon();
};

class Commands {
public:
    char pad0[0x4c];
    int unk4C;
    int unk50;
    static int __stdcall AttackStart(CCommand* param_1, CCObject* param_2);
};

float __fastcall ClampReach60(CCCreature* creature, float value);

// FUNCTION: 0x00742FD0
int __stdcall Commands::AttackStart(CCommand* param_1, CCObject* param_2)
{
    CCCreature* self = param_2->GetCreature();
    if (self != 0) {
    unsigned int id = param_1->GetData()->GetObject(0);
    CCObject* target = g_clientExoApp->GetObjectById(id);
    if (target != 0) {
    self->attack->targetId = id;
    float f = param_1->GetData()->GetFloat(5);
    int ranged = self->HasRangedWeapon();
    if (ranged == 1) {
        float reach = 65505.0f;
        char* p = self->attr.Get();
        CCItem* item = ((SlotItemLocation*)(p + 0x24))->ItemIn(0);
        if (item != 0) {
            unsigned short row = item->unk464;
            g_rules->GetFloat(6, row, 0x81f2a384, &reach);
        }
        reach = ClampReach60(self, reach);
        float pers = CCObject::PersonalSpaces((int*)self, (int*)target);
        CDataArrays* a = new CDataArrays();
        a->SetObject(0, id);
        a->SetFloat(0, reach);
        a->SetFloat(1, pers);
        a->SetFlag(7, 1);
        a->SetInteger(2, 1);
        a->SetFloat(5, f);
        self->AddSubAction(0xf, (int)a, 0, 0, 0);
    } else {
        CDataArrays* p = new CDataArrays();
        p->SetObject(0, id);
        p->SetFloat(1, 0.0f);
        p->SetFloat(0, 0.0f);
        p->SetFloat(3, self->PersonalSpace());
        p->SetFlag(1, 1);
        p->SetInteger(2, 1);
        p->SetFloat(5, f);
        self->AddSubAction(4, (int)p, 0, 0, 0);
    }
    CDataArrays* b = new CDataArrays(*param_1->GetData());
    b->SetInteger(0, (unsigned char)param_1->unk2);
    b->SetInteger(1, ranged);
    b->SetInteger(2, param_1->GetData()->GetInteger(2));
    b->SetObject(0, id);
    self->AddSubAction(0x32, (int)b, 0, 0, 0);
    return 1;
    }
    }
    return 0;
}
