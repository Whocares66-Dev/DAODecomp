extern "C" void __cdecl _invalid_parameter_noinfo();

class CreatureProperty {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual float GetModifier();
};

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
    float GetModifier(unsigned int id);
    CreatureProperty** GetProperty(unsigned int index);
    PropArray heroicProperties;
    bool dirty;
    static PropArray s_partyProperties;
};

// FUNCTION: 0x00643890
float CreatureProperties::GetModifier(unsigned int id)
{
    if (id < 1000 && id < size() && *Ptr(id)) {
        return (*GetProperty(id))->GetModifier();
    } else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000)) {
        return (*((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000))->GetModifier();
    } else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000)) {
        return (*((CreatureProperties*)&s_partyProperties)->GetProperty(id - 2000))->GetModifier();
    }
    return 0.0f;
}

