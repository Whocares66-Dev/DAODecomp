#pragma once
#include "CreaturePropertyAttribute.h"
namespace Gff4 { class BlockRef; }
class CreatureProperty;
namespace Gff4 { class Template; }
class CreatureProperties;

class CreaturePropertyDepletable : public CreaturePropertyAttribute
{
  public:
    CreaturePropertyDepletable(CreaturePropertyAttribute *, CreatureProperties *);
    CreaturePropertyDepletable(const CreaturePropertyDepletable &, void *);
    CreaturePropertyDepletable(CreatureProperties *, int);
    virtual int vf00();
    virtual CreatureProperty *Clone(CreatureProperties *);
    virtual void SetBase(float);
    virtual void AddModifier(float);
    virtual void SetModifier(float);
    virtual float GetCurrent();
    virtual void AddCurrent(float);
    virtual void SetCurrent(float);
    virtual void SetMinimumCurrent(float);
    virtual void Regenerate(int);
    virtual void SetRegenerationParameter(int, int);
    virtual int GetSaveStructType();
    virtual bool IsModified();
    virtual void WriteToSave(Gff4::BlockRef *);
    virtual void ReadFromSave(Gff4::BlockRef *);
    virtual void ClearModified();
    static int s_saveTemplate;
    static void DefineSaveStruct(Gff4::Template *, Gff4::RootedFile *);
    float current, currentAsCleared;
    int regenerationPropertyNonCombat, regenerationPropertyNonCombatAsCleared;
    int regenerationPropertyCombat, regenerationPropertyCombatAsCleared;
    bool noRegeneration;
    float minimumCurrent;
};
