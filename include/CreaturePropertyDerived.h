#pragma once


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
    Name name;
    float minimum;
    // floats first
    float minimumAsCleared;
    float maximum;
    float maximumAsCleared;
};

class DerivedFunctionality {
public:
    DerivedFunctionality(void* stats, int linkIndex);
    DerivedFunctionality(void* source, void* stats);
    virtual ~DerivedFunctionality();
    float Evaluate();
    int engineLink;
    void* owner;
    bool evaluating;
};

class CreaturePropertyDerived : public CreatureProperty, public DerivedFunctionality {
public:
    virtual void vf00();  /* override slot 0, not yet matched */
    virtual ~CreaturePropertyDerived();  // slot 1, 0x00795B70
    virtual void * Clone(void*stats);  // override slot 2, matched, 0x0079C910
    virtual float GetTotal();  // override slot 3, matched, 0x0079C970
    virtual int GetSaveStructType();  /* override slot 15, not yet matched, named after CreaturePropertyAttribute::GetSaveStructType */
    CreaturePropertyDerived(void *container, int engineLink);
    __forceinline CreaturePropertyDerived(CreaturePropertyDerived* source, void* stats) throw()
        : CreatureProperty(source), DerivedFunctionality(source ? (char*)source + 0x3c : 0, stats)
    {
    }
};

