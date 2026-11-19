#include <windows.h>

namespace Math { struct Vector4f; }
class CCObject;
class CCItem;
class CCCreatureStats;
class CScriptEvent;
class CDataArrays;
class AIMaster;

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
    int pad[1];
};
}

class Core {
public:
    bool VectorContains(unsigned int* value);
};

class CCCreatureStats {
public:
    char pad0[0xf8];
    Core activeModalAbilities;
};

class CCObject {
public:
    void QueuePlayerCommand(int a, int b, int c);
};

class CCCreature {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54();
    virtual void vf55(); virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64();
    virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68(); virtual void vf69();
    virtual void vf70(); virtual void vf71(); virtual void vf72(); virtual void vf73(); virtual void vf74();
    virtual void vf75(); virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84();
    virtual void vf85(); virtual void vf86(); virtual void vf87(); virtual void vf88(); virtual void vf89();
    virtual void vf90(); virtual void vf91(); virtual void vf92(); virtual void vf93(); virtual void vf94();
    virtual void vf95(); virtual void vf96(); virtual void vf97(); virtual void vf98(); virtual void vf99();
    virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103(); virtual void vf104();
    virtual void vf105(); virtual void vf106(); virtual void vf107(); virtual void vf108(); virtual void vf109();
    virtual void vf110(); virtual void vf111(); virtual void vf112(); virtual void vf113(); virtual void vf114();
    virtual void vf115();
    virtual int IsDead();
    char pad0[0x7c0];
    SmartData::Attribute attr;
    void SwitchModalAbilityOff(unsigned int row);
    bool ForScript_CanUseItem(CCItem* item);
};

class CCItem;

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    CCCreature* GetCreatureById(unsigned int id);
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};
extern CRules* g_rules;

class AIMaster {
public:
    void DeliverNow(unsigned int a, unsigned int b, int c, CScriptEvent* ev);
};

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
    void SetInteger(int index, int value);
    void SetObject(int index, void* value);
    void SetVector(unsigned int index, Math::Vector4f* value);
};

namespace std {
class wstring {
public:
    wstring();
    void operator=(const wstring& other);
    int pad[7];
};
}

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    virtual ~CScriptEvent();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};

class Orders {
public:
    static void OrderReceived(CCObject* param_1, unsigned param_2);
    static void __stdcall UseAbility(unsigned int row, unsigned int creatureId, unsigned int itemId, void* target, Math::Vector4f* vec);
};

// FUNCTION: 0x007F6690
void __stdcall Orders::UseAbility(unsigned int row, unsigned int creatureId, unsigned int itemId, void* target, Math::Vector4f* vec)
{
    if (row == 0) return;
    CCCreature* cr = g_clientExoApp->GetCreatureById(creatureId);
    if (cr == 0) return;
    if (cr->IsDead() == 1) return;
    Orders::OrderReceived((CCObject*)cr, (unsigned)target);
    CCCreatureStats* stats = cr->attr.Get();
    unsigned tmp = row;
    if (stats->activeModalAbilities.VectorContains(&tmp)) {
        cr->SwitchModalAbilityOff(row);
        return;
    }
    CCItem* item = g_clientExoApp->GetItemById(itemId);
    if (item != 0) {
        if (!cr->ForScript_CanUseItem(item)) return;
    }
    int out = 0;
    if (g_rules->GetInt(1, row, 0x57119dc9, &out) && out != 0) {
        CScriptEvent* ev = new CScriptEvent();
        ev->SetInteger(0, row);
        ev->SetObject(0, (void*)itemId);
        ev->type = out;
        g_clientExoApp->aiMaster->DeliverNow(creatureId, creatureId, 10, ev);
    } else {
        CDataArrays* arr = new CDataArrays();
        arr->SetInteger(0, row);
        arr->SetObject(0, target);
        arr->SetObject(1, (void*)itemId);
        arr->SetVector(0, vec);
        ((CCObject*)cr)->QueuePlayerCommand(0x19, (int)arr, 0);
    }
}
