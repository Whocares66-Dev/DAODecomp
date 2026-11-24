#include "CreatureProperty.h"
#include "DerivedFunctionality.h"

__declspec(noinline) DerivedFunctionality::DerivedFunctionality(void *stats, int linkIndex)
{
    engineLink = linkIndex;
    owner = (CreatureProperties *)stats;
    evaluating = false;
}

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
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
    : CreatureProperty(), DerivedFunctionality(stats, linkIndex), base(0.0f), baseAsCleared(0.0f)
{
}
