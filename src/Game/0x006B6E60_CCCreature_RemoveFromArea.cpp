// Candidate for 0x006B6E60 CCCreature::RemoveFromArea.

#include "MovementPath.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();
class CCArea;
class CCObject;


namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk[4];
};
}

class CAmbientDialogManager {
public:
    static CAmbientDialogManager* Get();
    void Clear(unsigned int id, bool b, int c);
};

class CClientExoApp {
public:
    CCObject* GetAreaOfEffectObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    T* cap;
    static T s_default;
    unsigned int Size() const
    {
        if (first == 0)
        {
            return 0;
        }
        return (unsigned int)(last - first);
    }
    T& operator[](unsigned int i) { if (!(i < Size())) _invalid_parameter_noinfo(); return first[i]; }
    T* At(unsigned int index) { if (index < Size()) return &(*this)[index]; return &s_default; }
};
}

__declspec(align(16)) struct Vec3f {
    float x;
    float y;
    float z;
    float w;
};

class CCArea {
public:
    void RemoveFromCreatureTree(void* creature);
};

class CCObject {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual CCArea* GetArea();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44();
    virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48();
    virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52();
    virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56();
    virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
    virtual void s61(); virtual void s62();
    virtual void RemoveFromArea();

    void ForScript_ClearAllCommands(bool a, bool b);
};

class CCCreature : public CCObject {
public:
    SmartData::Attribute attr4;
    char pad0[0xB9C - 0x14];
    ECBase::ECDynArray<unsigned int> owned;   // 0xB9C

    MovementPath* Movement();
    void DestroyPhysicsController();
    void SetEquippedItemsEffectsActive(bool active);
    void ResetRootMotion();
    void ReattachAreasOfEffect(Vec3f* p, int n);
    virtual void RemoveFromArea();
};


// FUNCTION: 0x006B6E60
void CCCreature::RemoveFromArea()
{
    unsigned int id = attr4.Get();
    CAmbientDialogManager::Get()->Clear(id, false, 1);
    MovementPath* mp = Movement();
    if (mp != 0)
    {
        mp->Clear();
    }
    CCArea* area = GetArea();
    if (area != 0)
    {
        area->RemoveFromCreatureTree(this);
        ForScript_ClearAllCommands(true, false);
    }
    Vec3f p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    ReattachAreasOfEffect(&p, -1);
    for (unsigned int i = 0; i < owned.Size(); ++i)
    {
        CCObject* o = g_clientExoApp->GetAreaOfEffectObjectById(*owned.At(i));
        if (o != 0)
        {
            o->RemoveFromArea();
        }
    }
    DestroyPhysicsController();
    SetEquippedItemsEffectsActive(false);
    CCObject::RemoveFromArea();
    ResetRootMotion();
}
