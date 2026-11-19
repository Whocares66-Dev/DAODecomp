// Candidate for 0x0079C910 CreaturePropertyDerived::Clone

class CreatureProperty {
public:
    CreatureProperty(void* source);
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
    DerivedFunctionality(void *source, void *stats);
    virtual ~DerivedFunctionality();
    int engineLink;
    void* owner;
    bool evaluating;
};

class CreaturePropertyDerived : public CreatureProperty, public DerivedFunctionality {
public:
    __forceinline CreaturePropertyDerived(CreaturePropertyDerived* source, void* stats) throw()
        : CreatureProperty(source), DerivedFunctionality(source ? (char*)source + 0x3c : 0, stats)
    {
    }
    virtual void vf00();
    virtual ~CreaturePropertyDerived();
    virtual void * Clone(void*stats);
    virtual float GetTotal();
    virtual int GetSaveStructType();
};

// FUNCTION: 0x0079C910
void * CreaturePropertyDerived::Clone(void*stats)
{
    return new CreaturePropertyDerived(this, stats);
}
