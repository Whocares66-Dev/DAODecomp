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

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    virtual float GetTotal();
    float base;
    float baseAsCleared;
};

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    virtual float GetTotal();
    float modifier;
    float modifierAsCleared;
};

// FUNCTION: 0x0079C760
float CreaturePropertyAttribute::GetTotal()
{
    float lo = this->minimum;
    float hi = this->maximum;
    double e = DerivedFunctionality::Evaluate();
    return Math::Clamp(this->GetBase() + e + this->modifier, hi, lo);
}
