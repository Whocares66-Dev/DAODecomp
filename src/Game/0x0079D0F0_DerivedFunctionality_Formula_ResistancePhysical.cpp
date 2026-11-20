extern "C" void __cdecl _invalid_parameter_noinfo();

class PropertyValue {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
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

PropertyValue* const CreatureProperties::s_def = 0;

__forceinline void LookupValue(CreatureProperties& props, unsigned int id, float& out) {
    PropertyValue* const* e = props.Ptr(id);
    if (*e != 0) {
        out = (*(PropertyValue**)props.GetProperty(id))->GetValue();
    } else {
        out = 0.0f;
    }
}

// FUNCTION: 0x0079D0F0
float __cdecl Formula_ResistancePhysical(void *properties)
{
    CreatureProperties& p = *(CreatureProperties*)properties;
    float v[3];
    LookupValue(p, 1, v[1]);
    LookupValue(p, 6, v[0]);
    LookupValue(p, 2, v[2]);
    float& c = v[2];
    c = ((v[1] - 10.0) + (v[0] - 10.0)) + (c - 10.0);
    c = c * 0.5;
    return c;
}
