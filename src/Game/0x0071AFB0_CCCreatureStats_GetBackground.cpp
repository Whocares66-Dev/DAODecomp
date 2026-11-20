extern "C" void __cdecl _invalid_parameter_noinfo();

class PropertyValue {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual float GetValue();
};

class CreatureProperties {
public:
    int pad0;
    PropertyValue** begin;
    PropertyValue** end;
    static PropertyValue* const s_def;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    PropertyValue*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    PropertyValue* const* Ptr(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_def;
    }
    void* GetProperty(unsigned int index);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;

    int GetBackground();
};

PropertyValue* const CreatureProperties::s_def = 0;

__forceinline float LookupValue(CreatureProperties& props) {
    PropertyValue* const* e = props.Ptr(0x25);
    if (*e != 0) {
        return (*(PropertyValue**)props.GetProperty(0x25))->GetValue();
    }
    return 0.0f;
}

// FUNCTION: 0x0071AFB0
int CCCreatureStats::GetBackground() {
    return (int)LookupValue(properties);
}
