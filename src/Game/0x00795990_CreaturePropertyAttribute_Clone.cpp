// Candidate for 0x00795990 CreaturePropertyAttribute::Clone.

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
    char pad0[0x3c - 4];
};

class DerivedFunctionality {
public:
    virtual ~DerivedFunctionality();
    int engineLink;
    void* owner;
    bool evaluating;
};

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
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

// FUNCTION: 0x00795990
void * CreaturePropertyAttribute::Clone(void*owner)
{
    return new CreaturePropertyAttribute(this, owner);
}
