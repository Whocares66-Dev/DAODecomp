// Isolate the reduced cross-header declarations; use each complete class below.
// Retain the original non-throwing constructor/destructor contracts.
#define DerivedFunctionality CreatureProperty_DerivedFunctionalityStub
#define CreatureProperty(...) CreatureProperty(__VA_ARGS__) throw()
#include "CreatureProperty.h"
#undef CreatureProperty
#undef DerivedFunctionality
#define CreatureProperty DerivedFunctionality_CreaturePropertyStub
#define DerivedFunctionality(...) DerivedFunctionality(__VA_ARGS__) throw()
#include "DerivedFunctionality.h"
#undef DerivedFunctionality
#undef CreatureProperty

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
