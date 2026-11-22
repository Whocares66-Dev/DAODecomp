#pragma once
namespace Gff4 {
class FieldType { public: unsigned int value; FieldType(unsigned int v) : value(v) {} FieldType(const FieldType& o) : value(o.value) {} };
class Template { public: void AddField(unsigned int, FieldType); };
}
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
    virtual void Regenerate();
    virtual void SetRegenerationParameter(int, int);
    virtual int GetSaveStructType() = 0;
    virtual bool IsModified();
    virtual void WriteToSave(void*);
    virtual void ReadFromSave(void*);
    virtual void ClearModified();
    wchar_t name[20];
    float minimum, minimumAsCleared, maximum, maximumAsCleared;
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
    CreaturePropertySimple(void*, void*);
    virtual void vf00();
    virtual ~CreaturePropertySimple();
    virtual void* Clone(void*);
    virtual float GetTotal();
    virtual void SetBase(float);
    virtual float GetBase();
    virtual int GetSaveStructType();
    __declspec(noinline) virtual bool IsModified();
    virtual void WriteToSave(void*);
    virtual void ReadFromSave(void*);
    virtual void ClearModified();
    static void DefineSaveStruct(Gff4::Template*, void*);
    float base, baseAsCleared;
};
class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
    CreaturePropertyAttribute(CreaturePropertyAttribute*, void*);
    virtual void vf00();
    virtual void* Clone(void*);
    virtual float GetTotal();
    virtual float GetModifier();
    virtual void AddModifier(float);
    virtual void SetModifier(float);
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(void*);
    virtual void ReadFromSave(void*);
    virtual void ClearModified();
    static int s_saveTemplate;
    static void DefineSaveStruct(Gff4::Template*, void*);
    union { float modifier; float unk54; };
    float modifierAsCleared;
};
