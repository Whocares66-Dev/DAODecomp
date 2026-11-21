extern "C" void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class Property {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual float GetValue();
};

class CreatureProperties {
public:
    int unk0;
    Property** begin;
    Property** end;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    Property*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    void* GetProperty(unsigned int index);
    Property** AtI(unsigned int n)
    {
        if (n < size())
            return &(*this)[n];
        return &dflt;
    }
    static Property* dflt;
};

__forceinline bool NotNull(Property** p) { return *p != 0; }

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;   // 0x190
};

class CCCreature {
public:
    char pad0[0x7C4];
    SmartData::Attribute<CCCreatureStats*> stats;   // 0x7C4
    int GetHealth();
};

// FUNCTION: 0x006AB4B0
int CCCreature::GetHealth()
{
    if (stats.Get() != 0)
    {
        CreatureProperties* props = &stats.Get()->properties;
        float value;
        if (7 < props->size() && *props->AtI(7) != 0)
            value = (*(Property**)props->GetProperty(7))->GetValue();
        else
            value = 0.0f;
        return (int)value;
    }
    return 0;
}

