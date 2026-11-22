#include <string.h>
#include "DerivedFunctionality.h"

// Storage and additional virtual slots of the property base, beyond the
// interface exposed by DerivedFunctionality.h.
class __declspec(novtable) CreaturePropertyStorage : public CreatureProperty {
public:
    CreaturePropertyStorage() {
        minimum = 0.0f;
        minimumAsCleared = 0.0f;
        maximum = 0.0f;
        maximumAsCleared = 0.0f;
        memset(name, 0, 20);
    }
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
    wchar_t name[20];
    float minimum, minimumAsCleared, maximum, maximumAsCleared;
};

__declspec(noinline) DerivedFunctionality::DerivedFunctionality(void *stats, int linkIndex)
{
    engineLink = linkIndex;
    owner = (CreatureProperties *)stats;
    evaluating = false;
}

class CreaturePropertySimple : public CreaturePropertyStorage, public DerivedFunctionality {
public:
    CreaturePropertySimple(void* stats, int linkIndex);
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

// FUNCTION: 0x0079C660
CreaturePropertySimple::CreaturePropertySimple(void* stats, int linkIndex)
    : CreaturePropertyStorage(), DerivedFunctionality(stats, linkIndex), base(0.0f), baseAsCleared(0.0f)
{
}
