#pragma once
#include "CreaturePropertySimple.h"
namespace Gff4 { class BlockRef; }
class CreatureProperty;
class CreatureProperties;
class CreaturePropertyAttribute : public CreaturePropertySimple
{
  public:
    CreaturePropertyAttribute(CreaturePropertyAttribute *, CreatureProperties *);
    CreaturePropertyAttribute(CreatureProperties *s, int l) : CreaturePropertySimple(s, l)
    {
        modifier = 0.0f;
        modifierAsCleared = 0.0f;
    }
    virtual int vf00();
    virtual CreatureProperty *Clone(CreatureProperties *);
    virtual float GetTotal();
    virtual float GetModifier();
    virtual void AddModifier(float);
    virtual void SetModifier(float);
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(Gff4::BlockRef *);
    virtual void ReadFromSave(Gff4::BlockRef *);
    virtual void ClearModified();
    static int s_saveTemplate;
    static void DefineSaveStruct(Gff4::Template *, Gff4::RootedFile *);
    union {
        float modifier;
        float unk54;
    };
    float modifierAsCleared;
};
