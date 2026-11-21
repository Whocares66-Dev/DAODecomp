class CCArea;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int size();
    unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void push_back(const T& value);
};
}

#include "CGameObject.h"

class CCCreature;
class CCObject : public CGameObject {
public:
    virtual void GetStrikePoint(float* out, int unused);
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(int a1, int a2);
    virtual void OnOrientationChanged();
    virtual int InMeleeReach(CCCreature* other, void* point);
    virtual void LoadFromStruct(void* gff4Struct);
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual bool ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(int a, float* out, int c, int d, int e);
    virtual float PersonalSpace();
    virtual CCArea* GetArea();
};

class CCCreature : public CGameObject {
public:
    bool IsInsideTriggerOrAOE(unsigned int id);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CCArea {
public:
    char pad0[0x680];
    ECBase::ECDynArray<unsigned int> ids;
};

class CCAreaOfEffectObject : public CCObject {
public:
    void GetCreaturesInside(void* outIds);
};

// FUNCTION: 0x007E5E60
void CCAreaOfEffectObject::GetCreaturesInside(void* outIds)
{
    CCArea* area = this->GetArea();
    if (area != 0) {
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int>& ids = area->ids;
        unsigned int count = ids.size();
        if (count > 0) {
            do {
                CCCreature* c = g_clientExoApp->GetCreatureById(ids[i]);
                if (c != 0) {
                    const unsigned int trigger = CGameObject_data.Get();
                    const bool inside = c->IsInsideTriggerOrAOE(trigger);
                    if (inside) {
                        unsigned int value = c->CGameObject_data.Get();
                        std::vector<unsigned int>* out = (std::vector<unsigned int>* volatile&)outIds;
                        out->push_back(value);
                    }
                }
                i = i + 1;
                count = ids.size();
            } while (i < count);
        }

    }

}
