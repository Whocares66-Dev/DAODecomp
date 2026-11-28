#pragma once
#include <string>
#include <vector>
#include "CreatureProperty.h"
#include "DerivedFunctionality.h"
#include "Gff4/Template.h"

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality
{
  public:
    CreaturePropertySimple(void *, void *);
    CreaturePropertySimple(void *, int);
    virtual void vf00();
    virtual ~CreaturePropertySimple()
    {
    }
    virtual void *Clone(void *);
    virtual float GetTotal();
    virtual void SetBase(float);
    virtual float GetBase();
    virtual int GetSaveStructType();
    __declspec(noinline) virtual bool IsModified();
    virtual void WriteToSave(void *);
    virtual void ReadFromSave(void *);
    virtual void ClearModified();
    static int s_saveTemplate;
    static void DefineSaveStruct(Gff4::Template *, void *);
    float base, baseAsCleared;
};
