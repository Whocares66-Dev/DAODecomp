// Candidate for 0x00A675D0 AnimBaseWield::SetWeaponHeraldryMap. Check: python tools/daocheck.py <this file>
#include "ECBase/ECString.h"

namespace std {


template<class T>
class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { if (!first) return 0; return last - first; }
    int unk00;
    T* first;
    T* last;
    T* end;
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(const void* name, const void* resourceName);
};
}

class WieldObj {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance* GetMaterial();
};

class WeaponObj {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void GetHeraldryList(int flag, std::vector<void*>* out);
};

struct HeraldryMap {
    int pad[5];
    int count;
};

class PtrVector_AtOrDefault { public: static void* s_default; };

class AnimBaseWield {
public:
    WeaponObj* GetWeapon(int slot);
    bool SetWeaponHeraldryMap(unsigned char slot, void* heraldryMap);
};

// The parameter name is the caller's temporary, built before the material is reached (no /GS buffer cookie).
static __forceinline void SetHeraldryTexture(const ECBase::ECString& name, std::vector<void*>& list, unsigned int i,
                                             void* heraldryMap)
{
    void** pp;
    if (!list.first || i >= list.size()) pp = (void**)&PtrVector_AtOrDefault::s_default;
    else pp = list.first+i;
    WieldObj* obj = (WieldObj*)*pp;
    obj->GetMaterial()->SetTextureParameter(&name, heraldryMap);
}

// FUNCTION: 0x00A675D0
bool AnimBaseWield::SetWeaponHeraldryMap(unsigned char slot, void* heraldryMap)
{
    HeraldryMap* hm = (HeraldryMap*)heraldryMap;
    if ((unsigned char)(slot - 3) <= 1 && hm->count != 0) {
        if (GetWeapon(slot) != 0) {
            std::vector<void*> list(0);
            WeaponObj* w = GetWeapon(slot);
            w->GetHeraldryList(1, &list);
            for (unsigned int i = 0; i < list.size(); i++) {
                SetHeraldryTexture(L"mml_tHeraldryMap", list, i, heraldryMap);
            }
        }
    }
    return true;
}
