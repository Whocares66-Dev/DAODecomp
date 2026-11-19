// Candidate for 0x0079C450 CreaturePropertySimple::ClearModified. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CreatureProperty {
public:
    virtual void vf00() = 0;
    virtual ~CreatureProperty();
    virtual void* Clone(void* owner) = 0;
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
    virtual void WriteToSave(void* s);
    virtual void ReadFromSave(void* s);
    virtual void ClearModified();
    int pad4[10];
    float minimum, minimumAsCleared, maximum, maximumAsCleared;
};

class DerivedFunctionality {
public:
    virtual ~DerivedFunctionality();
    int engineLink;
    void* owner;
    int evaluating;
};

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    float base;           // +0x4C
    float baseAsCleared;  // +0x50

    virtual void ClearModified();
};

__declspec(noinline) void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

// FUNCTION: 0x0079C450
void CreaturePropertySimple::ClearModified()
{
    CreatureProperty::ClearModified();
    baseAsCleared = base;
}
