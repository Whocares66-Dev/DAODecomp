// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ. Code: ctor CreaturePropertyAttribute(CreaturePropertyAttribute* source, void* stats) : CreaturePropertySimple(source, stats) { modifier/modifierAsCleared = source's }. Only remaining issue is one reference problem: checker wants the base call target named CreaturePropertySimple::CreaturePropertySimple_copy (0x0079C610), but the real source is a constructor, so the declared name is CreaturePropertySimple::CreaturePropertySimple. NAME: 0x0079C610 CreaturePropertySimple_copy cannot be right as a member name because the call is the base-class constructor (vftable stores follow in the caller). Also 0x0079C720 itself is a constructor, not a function returning void*.
// Candidate for 0x0079C720 CreaturePropertyAttribute::CreaturePropertyAttribute_copy. Check: python tools/daocheck.py <this file>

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
    int pad0[0x28 / 4];  // +0x4 name (wchar_t[20]) and fields up to +0x3C
    float minimum;
    float minimumAsCleared;
    float maximum;
    float maximumAsCleared;
};

class DerivedFunctionality {
public:
    virtual ~DerivedFunctionality();
    int engineLink;
    void * owner;
    bool evaluating;
};

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    CreaturePropertySimple(void*source, void*stats);
    virtual void vf00();
    virtual ~CreaturePropertySimple();
    virtual void * Clone(void*stats);
    virtual float GetTotal();
    virtual void SetBase(float value);
    virtual float GetBase();
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(void*structReaderOrWriter);
    virtual void ReadFromSave(void*structReaderOrWriter);
    virtual void ClearModified();
    float base;
    float baseAsCleared;
};

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    CreaturePropertyAttribute(CreaturePropertyAttribute*source, void*stats);
    virtual void vf00();
    virtual void * Clone(void*owner);
    virtual float GetTotal();
    virtual float GetModifier();
    virtual void AddModifier(float value);
    virtual void SetModifier(float value);
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(void*structReaderOrWriter);
    virtual void ReadFromSave(void*structReaderOrWriter);
    virtual void ClearModified();
    float modifier;
    float modifierAsCleared;
};

// FUNCTION: 0x0079C720
CreaturePropertyAttribute::CreaturePropertyAttribute(CreaturePropertyAttribute*source, void*stats)
    : CreaturePropertySimple(source, stats)
{
    modifier = source->modifier;
    modifierAsCleared = source->modifierAsCleared;
}
