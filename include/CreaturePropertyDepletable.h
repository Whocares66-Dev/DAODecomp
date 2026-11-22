#pragma once
class CreatureProperties { public: float GetTotal(int); };
class DerivedFunctionality {
public:
    virtual ~DerivedFunctionality();
    int engineLink;
    union { int unk44; CreatureProperties* owner; };
    bool evaluating;
};
class CreatureProperty {
public:
    virtual void vf00() = 0;
    virtual ~CreatureProperty();
    virtual void* Clone(void*) = 0;
    virtual float GetTotal() = 0;
    virtual void SetBase(float);
    virtual float GetBase();
    virtual float GetModifier();
    virtual void AddModifier(float);
    virtual void SetModifier(float);
    virtual float GetCurrent();
    virtual void AddCurrent(float);
    virtual void SetCurrent(float);
    virtual void SetMinimumCurrent(float);
    virtual void Regenerate(int);
    virtual void SetRegenerationParameter(int,int);
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(void*);
    virtual void ReadFromSave(void*);
    virtual void ClearModified();
    int pad0[10];
    float minimum, minimumAsCleared, maximum, maximumAsCleared;
};
class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    CreaturePropertySimple(void*, int);
    virtual void vf00();
    virtual ~CreaturePropertySimple();
    virtual void* Clone(void*);
    virtual float GetTotal();
    virtual void SetBase(float);
    virtual float GetBase();
    void ClearModified();
    float base, baseAsCleared;
};
class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    CreaturePropertyAttribute(void* source, void* stats);
    CreaturePropertyAttribute(void* s, int l) : CreaturePropertySimple(s, l) {}
    virtual void* Clone(void*);
    virtual float GetTotal();
    bool IsModified();
    void ClearModified();
    void WriteToSave(void*);
    void ReadFromSave(void*);
    static void DefineSaveStruct(void*, void*);
    float modifier, modifierAsCleared;
};
class CreaturePropertyDepletable : public CreaturePropertyAttribute {
public:
    CreaturePropertyDepletable(void*, void*);
    CreaturePropertyDepletable(const CreaturePropertyDepletable&, void*);
    CreaturePropertyDepletable(void*, int);
    virtual ~CreaturePropertyDepletable() {}
    virtual void vf00();
    virtual void* Clone(void*);
    virtual void SetBase(float);
    virtual void AddModifier(float);
    virtual void SetModifier(float);
    virtual float GetCurrent();
    virtual void AddCurrent(float);
    virtual void SetCurrent(float);
    virtual void SetMinimumCurrent(float);
    virtual void Regenerate(int);
    virtual void SetRegenerationParameter(int,int);
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(void*);
    virtual void ReadFromSave(void*);
    virtual void ClearModified();
    static int s_saveTemplate;
    static void DefineSaveStruct(void*, void*);
    float current, currentAsCleared;
    int regenerationPropertyNonCombat, regenerationPropertyNonCombatAsCleared;
    int regenerationPropertyCombat, regenerationPropertyCombatAsCleared;
    bool noRegeneration;
    float minimumCurrent;
};
