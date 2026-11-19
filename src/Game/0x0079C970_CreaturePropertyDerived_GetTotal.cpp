// Stand-in declarations for CreaturePropertyDerived::GetTotal (0x0079C970)

namespace Math {
    float __cdecl Clamp(float value, float maximum, float minimum);
}

class CreatureProperty {
public:
    virtual void vf00() = 0;
    virtual ~CreatureProperty();
    virtual void * Clone(void*owner) = 0;
    virtual float GetTotal() = 0;
    virtual void SetBase(float value);
    virtual float GetBase();
    virtual float GetModifier();
    virtual void AddModifier(float value);
    virtual void SetModifier(float value);
    virtual float GetCurrent();
    virtual void AddCurrent(float value);
    virtual void SetCurrent(float value);
    virtual void SetMinimumCurrent(float value);
    virtual void Regenerate();
    virtual void SetRegenerationParameter(int kind, int value);
    virtual int GetSaveStructType() = 0;
    virtual bool IsModified();
    virtual void WriteToSave(void*structReaderOrWriter);
    virtual void ReadFromSave(void*structReaderOrWriter);
    virtual void ClearModified();
    wchar_t name[20];
    float minimum;
    float minimumAsCleared;
    float maximum;
    float maximumAsCleared;
};

class DerivedFunctionality {
public:
    virtual ~DerivedFunctionality();
    float Evaluate();
    int engineLink;
    void* owner;
    bool evaluating;
};

class CreaturePropertyDerived : public CreatureProperty, public DerivedFunctionality {
public:
    virtual void vf00();
    virtual ~CreaturePropertyDerived();
    virtual void * Clone(void*stats);
    virtual float GetTotal();
    virtual int GetSaveStructType();
};

// FUNCTION: 0x0079C970
float CreaturePropertyDerived::GetTotal()
{
    struct Range { float lo; float hi; };
    Range r;
    r.lo = this->minimum;
    r.hi = this->maximum;
    return Math::Clamp(DerivedFunctionality::Evaluate(), r.hi, r.lo);
}
