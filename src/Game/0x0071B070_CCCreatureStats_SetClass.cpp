extern "C" void __cdecl _invalid_parameter_noinfo();

class CreatureProperty {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void SetValue(float value);
    virtual float GetValue();
};

class CreatureProperties {
public:
    int pad0;
    CreatureProperty** begin;
    CreatureProperty** end;
    static CreatureProperty* const s_def;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    CreatureProperty*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    CreatureProperty* const* Ptr(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_def;
    }
    void* GetProperty(unsigned int index);
    int padC[5];
    unsigned char flag20;
    char pad21[3];
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;

    void SetClass(int classId);
    void SetClassName(int classId);
    void SetClassHasMana(int classId);
};

CreatureProperty* const CreatureProperties::s_def = 0;

__forceinline void StoreValue(CreatureProperties& props, float value) {
    CreatureProperty* const* e = props.Ptr(0x1b);
    if (*e != 0) {
        CreatureProperty* obj = *(CreatureProperty**)props.GetProperty(0x1b);
        obj->SetValue(value);
    } else {
        props.flag20 = 1;
    }
}
// FUNCTION: 0x0071B070
void CCCreatureStats::SetClass(int classId) {
    float value;
    (volatile float&)value = (float)classId;
    StoreValue(properties, value);
    SetClassName(classId);
    SetClassHasMana(classId);
}
