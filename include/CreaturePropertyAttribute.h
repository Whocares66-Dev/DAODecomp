#pragma once
#include "CreaturePropertySimple.h"
class CreaturePropertyAttribute : public CreaturePropertySimple
{
  public:
    CreaturePropertyAttribute(CreaturePropertyAttribute *, void *);
    CreaturePropertyAttribute(void *source, void *stats);
    CreaturePropertyAttribute(void *s, int l) : CreaturePropertySimple(s, l)
    {
        modifier = 0.0f;
        modifierAsCleared = 0.0f;
    }
    virtual void vf00();
    virtual void *Clone(void *);
    virtual float GetTotal();
    virtual float GetModifier();
    virtual void AddModifier(float);
    virtual void SetModifier(float);
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(void *);
    virtual void ReadFromSave(void *);
    virtual void ClearModified();
    static int s_saveTemplate;
    static void DefineSaveStruct(Gff4::Template *, void *);
    union {
        float modifier;
        float unk54;
    };
    float modifierAsCleared;
};
