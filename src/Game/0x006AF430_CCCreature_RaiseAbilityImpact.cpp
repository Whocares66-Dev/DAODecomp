// Candidate for 0x006AF430 CCCreature::RaiseAbilityImpact. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, int start);
};
}

namespace Math {
struct Vector4f { float v[4]; };
}

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    char pad0[0x10];
};
}

class AnimBase {
public:
    char pad0[0x13c];
    int animationId;   // 0x13c
};

class SEffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual AnimBase* GetAnimation();
};

class AnimationEvent {
public:
    int GetAnimationId();
};

class CDataArrays {
public:
    char pad0[0x20];
    int type20;
    void* ptr24;
    void* ptr28;
    std::wstring name2c;
    void SetObject(unsigned int index, void* value);
    void SetInteger(unsigned int index, int value);
    void SetVector(unsigned int index, Math::Vector4f* value);
};

class CScriptEvent : public CDataArrays {
public:
    char pad1[0x50 - 0x48];
    CScriptEvent();
};

class Abilities {
public:
    bool SetItemObjectForAbility(void* data, int ability, int objectId, int index);
};

class FormPackage {
public:
    static void __cdecl WaitLoadedForAbility(int ability);
};

int __cdecl GetAbilityType(unsigned int ability, int hint);

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;   // 0x1ac
    void* GetItemById(unsigned int id);
};

namespace Core {
class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};
}

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute attr4;      // 0x04
    char pad1[0x70 - 0x14];
    SEffectsHolder effects;          // 0x70
    unsigned int* GetCastRecord();
    void RaiseAbilityImpact(CScriptEvent* param_1);
};

// FUNCTION: 0x006AF430
void CCCreature::RaiseAbilityImpact(CScriptEvent* param_1)
{
    unsigned int* rec = GetCastRecord();
    SmartData::Attribute* attrp = &attr4;
    bool bVar6 = false;
    if (param_1 != 0)
    {
        int iVar3 = ((AnimationEvent*)param_1)->GetAnimationId();
        AnimBase* anim = effects.GetAnimation();
        bVar6 = iVar3 != anim->animationId;
    }
    if (rec[0] != 0 && !bVar6)
    {
        FormPackage::WaitLoadedForAbility(rec[0]);
        CDataArrays* ev = new CScriptEvent();
        void* pvVar5 = (void*)attr4.Get();
        ev->type20 = 0x1f;
        ev->ptr24 = pvVar5;
        ev->SetObject(0, pvVar5);
        ((Abilities*)this)->SetItemObjectForAbility(ev, rec[0], rec[0xf], 1);
        ev->SetObject(2, (void*)rec[1]);
        ev->ptr28 = (void*)rec[1];
        unsigned int val = rec[0];
        ev->SetInteger(0, val);
        ev->SetInteger(1, rec[2]);
        unsigned int c = rec[3];
        rec[3] = c + 1;
        ev->SetInteger(2, c);
        if (rec[0xd] != 0)
        {
            int r = 0;
            if (((ECBase::ECString*)(rec + 8))->Find(L"Left", r))
                r = 1;
            ev->SetInteger(3, r);
        }
        ev->SetVector(0, (Math::Vector4f*)(rec + 4));
        {
            std::wstring tmp(L"ability_core");
            ev->name2c = tmp;
        }
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)attr4.Get(), (int)attr4.Get(), 10, (int)ev);
        if (GetAbilityType(rec[0], 0) == 4)
        {
            void* item = g_clientExoApp->GetItemById(rec[0xf]);
            if (item != 0)
            {
                void* removed = (void*)attr4.Get();
                ((Core::Core*)((char*)item + 0x6ec))->VectorRemoveValue<void*>(&removed);
            }
        }
    }
}
