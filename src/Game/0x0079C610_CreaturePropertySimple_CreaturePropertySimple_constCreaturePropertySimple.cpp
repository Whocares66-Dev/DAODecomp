class CreatureProperty {
public:
    CreatureProperty(void* source) throw();
    virtual void vf00() = 0;
    virtual ~CreatureProperty() throw();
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
    DerivedFunctionality(void* source, void* stats) throw();
    virtual ~DerivedFunctionality() throw();
    int engineLink;
    void* owner;
    int evaluating;
};

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    CreaturePropertySimple(const CreaturePropertySimple* source, void* stats);
    virtual void vf00();
    virtual ~CreaturePropertySimple();
    virtual void* Clone(void* stats);
    virtual float GetTotal();
    virtual void SetBase(float value);
    virtual float GetBase();
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(void* s);
    virtual void ReadFromSave(void* s);
    virtual void ClearModified();
    float base;           // +0x4C
    float baseAsCleared;  // +0x50
};

// FUNCTION: 0x0079C610
CreaturePropertySimple::CreaturePropertySimple(const CreaturePropertySimple* source, void* stats)
    : CreatureProperty(const_cast<CreaturePropertySimple*>(source)),
      DerivedFunctionality(source ? (void*)((char*)source + 0x3c) : 0, stats)
{
    base = source->base;
    baseAsCleared = source->baseAsCleared;
}
