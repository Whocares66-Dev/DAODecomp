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
    virtual void vf28();
    virtual void SetCurrent(float value);
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    int unkC;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* Ptr(unsigned int index) {
        if (index < size()) return &(*this)[index];
        return &s_default;
    }
    static T s_default;
};
}

class CreatureProperties : public ECBase::ECDynArray<CreatureProperty*> {
public:
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    bool dirty;
    static CreatureProperties s_partyProperties;
    CreatureProperty** GetProperty(unsigned int index);
    CreatureProperties* heroic() { return (CreatureProperties*)&heroicProperties; }
    void SetCurrent(unsigned int id, float value);
};

// FUNCTION: 0x0066C960
void CreatureProperties::SetCurrent(unsigned int id, float value)
{
    if (id < 1000) {
        if (id < size() && *Ptr(id)) {
            (*GetProperty(id))->SetCurrent(value);
            goto done;
        }
    } else if (id < 2000) {
        unsigned int n = heroicProperties.size();
        unsigned int idx = id - 1000;
        if (idx < n && *heroic()->GetProperty(idx)) {
            (*heroic()->GetProperty(idx))->SetCurrent(value);
            goto done;
        }
    }
    if (id >= 2000) {
        unsigned int n = s_partyProperties.size();
        unsigned int idx = id - 2000;
        if (idx < n && *s_partyProperties.Ptr(idx)) {
            (*s_partyProperties.GetProperty(idx))->SetCurrent(value);
        }
    }
done:
    dirty = true;
}
