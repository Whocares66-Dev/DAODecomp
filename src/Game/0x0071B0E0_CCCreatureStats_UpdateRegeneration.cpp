extern "C" void __cdecl _invalid_parameter_noinfo();
class CreatureProperty {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual float GetCurrent();
};
namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void vf00();
    T* begin;
    T* end;
    int unkC;
    static T s_default;
    __forceinline unsigned size() const { return begin == 0 ? 0 : (unsigned)(end-begin); }
    __forceinline T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin+n);
    }
    __forceinline T* Ptr(unsigned i) {
        if (i < size()) return &(*this)[i];
        return &s_default;
    }
};
}
typedef ECBase::ECDynArray<CreatureProperty*> PropArray;
class CreatureProperties : public PropArray {
public:
    PropArray heroicProperties;
    unsigned char unk20;
    static PropArray s_partyProperties;
    CreatureProperty** GetProperty(unsigned id);
    __forceinline float GetCurrent(unsigned id) {
        if (id < 1000 && id < size() && *Ptr(id)) {
            return (*GetProperty(id))->GetCurrent();
        } else if (id >= 1000 && id < 2000 && id-1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id-1000)) {
            return (*((CreatureProperties*)&heroicProperties)->GetProperty(id-1000))->GetCurrent();
        } else if (id >= 2000 && id-2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id-2000)) {
            return (*((CreatureProperties*)&s_partyProperties)->GetProperty(id-2000))->GetCurrent();
        }
        return 0.0f;
    }
    __forceinline float InlineCurrent(unsigned id) {
        if (id < 1000 && id < size() && *Ptr(id)) {
            return (*Ptr(id))->GetCurrent();
        } else if (id >= 1000 && id < 2000 && id-1000 < heroicProperties.size() && *((CreatureProperties*)&heroicProperties)->GetProperty(id-1000)) {
            return (*((CreatureProperties*)&heroicProperties)->GetProperty(id-1000))->GetCurrent();
        } else if (id >= 2000 && id-2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id-2000)) {
            return (*((CreatureProperties*)&s_partyProperties)->GetProperty(id-2000))->GetCurrent();
        }
        return 0.0f;
    }
};

class CCCreatureStats {
public:
    char pad0[0x58];
    int regenerationAccumulatorMs;
    char pad1[0x190 - 0x5c];
    CreatureProperties properties;
    void NotifyPropertyChanged(int property, float oldValue, int flag);
    void RegenerateAll(int flag);
    void UpdateRegeneration(int delta, bool flag);
};

// FUNCTION: 0x0071B0E0
void CCCreatureStats::UpdateRegeneration(int delta, bool flag) {
    regenerationAccumulatorMs += delta;
    int threshold;
    int rflag;
    if (flag) {
        threshold = 2000;
        rflag = 1;
    } else {
        threshold = 3000;
        rflag = 0;
    }
    CreatureProperties* props = &properties;
    CreatureProperty** start = props->begin;
    float v7 = props->GetCurrent(7);
    float v8 = props->GetCurrent(8);
    while (regenerationAccumulatorMs > threshold) {
        regenerationAccumulatorMs -= threshold;
        if (props->InlineCurrent(7) > 0.0f) {
            ((CCCreatureStats*)props)->RegenerateAll(rflag);
            properties.unk20 = 1;
        }
    }
    NotifyPropertyChanged(7, v7, 1);
    NotifyPropertyChanged(8, v8, 1);
}

