// Candidate for 0x0071F520 CCCreatureStats::LoadFromTemplate.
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

class CRules {
public:
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};
extern CRules* g_rules;

class CResGFF {
public:
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned int defaultValue);
};

class CreatureProperties {
public:
    int pad0;
    PropertyValue** begin;
    PropertyValue** end;
    int pad1[6];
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
    void ResetToDefaultsFromTemplate(void* templateStruct, void* context);
    void ClearAllModified();
};

class CCCreatureStats {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CCCreatureStats();
    virtual int LoadFromTemplate(CResGFF* gff, unsigned int* structure, unsigned int flags);
    char pad0[0x5c];
    unsigned char startingPackage;
    int perceptionClass;
    float perceptionRange;
    char pad1[0x190 - 0x6c];
    CreatureProperties properties;
    void SetClass(int classId);
    void LoadTemplateAbilityLists(void* gff, void* structure);
};

PropertyValue* const CreatureProperties::s_def = 0;

__forceinline float LookupValue(CreatureProperties& props) {
    PropertyValue* const* e = props.Ptr(0x1b);
    if (*e != 0) {
        return (*(PropertyValue**)props.GetProperty(0x1b))->GetValue();
    }
    return 0.0f;
}

// FUNCTION: 0x0071F520
int CCCreatureStats::LoadFromTemplate(CResGFF* gff, unsigned int* structure, unsigned int flags) {
    properties.ResetToDefaultsFromTemplate(gff, structure);
    if ((flags & 1) != 0) {
        properties.ClearAllModified();
    }
    SetClass((short)LookupValue(properties));
    int ok;
    union { unsigned char b; unsigned int u; } def;
    def.b = startingPackage;
    startingPackage = gff->ReadFieldBYTE(structure, "StartingPackage", &ok, def.u);
    LoadTemplateAbilityLists(gff, structure);
    def.u = perceptionClass;
    def.u = gff->ReadFieldBYTE(structure, "PerceptionClass", &ok, def.u);
    if (ok != 0) {
        perceptionClass = def.u;
    }
    float range;
    if (g_rules->GetFloat(0x86, def.u, 0x45bd822c, &range)) {
        perceptionRange = range;
    }
    return 1;
}
