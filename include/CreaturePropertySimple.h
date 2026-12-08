#pragma once
#include <string>
#include <vector>
#include "CreatureProperty.h"
#include "DerivedFunctionality.h"
#include "Gff4/Template.h"
namespace Gff4 { class BlockRef; }
class CreatureProperties;

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality
{
  public:
    CreaturePropertySimple(CreaturePropertySimple *, CreatureProperties *);
    CreaturePropertySimple(CreatureProperties *, int);
    virtual int vf00();
    virtual ~CreaturePropertySimple()
    {
    }
    virtual CreatureProperty *Clone(CreatureProperties *);
    virtual float GetTotal();
    virtual void SetBase(float);
    virtual float GetBase();
    virtual int GetSaveStructType();
    __declspec(noinline) virtual bool IsModified();
    virtual void WriteToSave(Gff4::BlockRef *);
    virtual void ReadFromSave(Gff4::BlockRef *);
    virtual void ClearModified();
    static int s_saveTemplate;
    static void DefineSaveStruct(Gff4::Template *, Gff4::RootedFile *);
    float base, baseAsCleared;
};
