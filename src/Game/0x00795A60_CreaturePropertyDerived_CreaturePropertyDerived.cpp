// Candidate for 0x00795A60 CreaturePropertyDerived::CreaturePropertyDerived

class CreatureProperty {
public:
    struct Name {
        int a[5];
        int b[5];

    };
    __forceinline CreatureProperty()
        : minimum(0.0f), minimumAsCleared(0.0f), maximum(0.0f), maximumAsCleared(0.0f)
    {
        for (int i = 0; i < 5; i++) name.a[i] = 0;
    }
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
    Name name;
    float minimum;
    // floats first
    float minimumAsCleared;
    float maximum;
    float maximumAsCleared;
};

class DerivedFunctionality {
public:
    DerivedFunctionality(void *stats, int linkIndex);
    virtual ~DerivedFunctionality();
    int engineLink;
    void* owner;
    bool evaluating;
};

class CreaturePropertyDerived : public CreatureProperty, public DerivedFunctionality {
public:
    CreaturePropertyDerived(void *container, int engineLink);
    virtual void vf00();
    virtual ~CreaturePropertyDerived();
    virtual void * Clone(void*stats);
    virtual float GetTotal();
    virtual int GetSaveStructType();
};

// FUNCTION: 0x00795A60
CreaturePropertyDerived::CreaturePropertyDerived(void *container, int engineLink)
    : CreatureProperty(), DerivedFunctionality(container, engineLink)
{
}
