// Candidate for 0x006B19B0 CCCreature::ReapplyGoreThreshold.

namespace Graphics {
class MaterialObjectInstance;
}

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T>
class vector {
public:
    int allocator;
    T* first;
    T* last;
    T* end;
    vector(int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class CAppearance {
public:
    unsigned short GetSlotBaseItem(unsigned char slot);
    unsigned char GetSlotVariation(unsigned char slot);
    void SetSlotGore(unsigned char slot, float value);
    float ForScript_GetCreatureGoreLevel();
};

class ScriptBackend {
public:
    float ForScript_GetCreatureGoreLevel();
};

class WeaponObj {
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
    virtual void vf24();
    virtual void vf25();
    virtual void FillVector(int which, std::vector<void*>* out);
};

class MaterialHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual Graphics::MaterialObjectInstance* GetMaterial();
};

class AnimBaseWield {
public:
    int pad0[4];
    unsigned char flags;   // 0x10
    WeaponObj* GetWeapon(int index);
};

class PtrVector_AtOrDefault {
public:
    static void* s_default;
};

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetFloatParameter(std::wstring* name, float* value, bool flag);
};
}

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

class CCItem {
public:
    static void RemoveAllEffectsCallback();
    static void ApplyAllEffectsCallback();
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
    virtual AnimBaseWield* GetAnimation();
};

unsigned char EquipWeaponModel(unsigned char slot, CAppearance* app, AnimBaseWield* anim, unsigned int attr);

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute attr4;      // 0x004
    char pad1[0x70 - 0x14];
    SEffectsHolder effects;          // 0x070
    char pad2[0x2C5 - 0x74];
    unsigned char active;            // 0x2C5
    char pad3[0x7B0 - 0x2C6];
    CAppearance* appearance;         // 0x7B0

    void ReloadHeldItemModel(unsigned char slot);
    void ForEachHandSlotItem(void* callback);
    bool ReapplyGoreThreshold(float value);
};

// FUNCTION: 0x006B19B0
bool CCCreature::ReapplyGoreThreshold(float value)
{
    AnimBaseWield* anim = effects.GetAnimation();
    if (anim != 0 && (anim->flags & 2) != 0)
    {
        ForEachHandSlotItem((void*)CCItem::RemoveAllEffectsCallback);
        CAppearance* appearance = (CAppearance*&)value;
        unsigned char weaponIndex = 3;
        unsigned char slot = 3;
        do
        {
            ReloadHeldItemModel(slot);
            if (appearance->GetSlotBaseItem(slot) != 0xffff)
            {
                if (appearance->GetSlotVariation(slot) != 0xff)
                {
                    unsigned int attr = attr4.Get();
                    if (!EquipWeaponModel(slot, appearance, anim, attr))
                    {
                        this->appearance->SetSlotGore(slot, 0.0f);
                    }
                }
            }
            double before = (double)this->appearance->ForScript_GetCreatureGoreLevel();
            if (appearance->ForScript_GetCreatureGoreLevel() != before)
            {
                WeaponObj* weapon = anim->GetWeapon(weaponIndex);
                if (weapon != 0)
                {
                    std::vector<void*> vec(0);
                    weapon->FillVector(1, &vec);
                    int count;
                    if (vec.first == 0) count = 0;
                    else count = (int)(vec.last - vec.first);
                    for (unsigned int i = 0; (int)i < count; ++i)
                    {
                        void** p;
                        if (vec.first == 0 || i >= (unsigned int)(vec.last - vec.first))
                            p = &PtrVector_AtOrDefault::s_default;
                        else
                            p = &vec.first[i];
                        MaterialHolder* h = (MaterialHolder*)*p;
                        Graphics::MaterialObjectInstance* mat = h->GetMaterial();
                        if (mat != 0)
                        {
                            value = appearance->ForScript_GetCreatureGoreLevel();
                            std::wstring name(L"mml_fGoreThreshold");
                            mat->SetFloatParameter(&name, &value, false);
                        }
                    }
                }
            }
            ++weaponIndex;
            slot = (unsigned char)(slot + 1);
        } while (slot < 5);
        if (active != 0)
        {
            ForEachHandSlotItem((void*)CCItem::ApplyAllEffectsCallback);
        }
    }
    return 1;
}
