#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    virtual void vf00();
    T* begin;
    T* end;
    int unkC;
    static T s_default;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T* Ptr(unsigned int index) {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
}

typedef ECBase::ECDynArray<CreatureProperty*> PropArray;

class CreatureProperties : public PropArray {
public:
    void AddModifier(unsigned int id, float value);
    CreatureProperty** GetProperty(unsigned int index);
    PropArray heroicProperties;
    bool dirty;
    static PropArray s_partyProperties;
};

// FUNCTION: 0x0071A800
void CreatureProperties::AddModifier(unsigned int id, float value)
{
    if (id < 1000 && id < size() && *Ptr(id)) {
        (*GetProperty(id))->AddModifier(value);
    } else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000)) {
        (*((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000))->AddModifier(value);
    } else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000)) {
        (*((CreatureProperties*)&s_partyProperties)->GetProperty(id - 2000))->AddModifier(value);
    }
    dirty = true;
}
