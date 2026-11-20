extern "C" void __cdecl _invalid_parameter_noinfo();

class CreatureProperty {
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
    virtual void AddCurrent(float value);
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
    void AddCurrent(unsigned int id, float value);
    CreatureProperty** GetProperty(unsigned int index);
    PropArray heroicProperties;
    bool dirty;
    static PropArray s_partyProperties;
};

// FUNCTION: 0x0071A710
void CreatureProperties::AddCurrent(unsigned int id, float value)
{
    if (id < 1000 && id < size() && *Ptr(id)) {
        (*GetProperty(id))->AddCurrent(value);
    } else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000)) {
        (*((CreatureProperties*)&heroicProperties)->GetProperty(id - 1000))->AddCurrent(value);
    } else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000)) {
        (*((CreatureProperties*)&s_partyProperties)->GetProperty(id - 2000))->AddCurrent(value);
    }
    dirty = true;
}
