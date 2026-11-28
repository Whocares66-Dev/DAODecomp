#pragma once
#include "CreaturePropertyAttribute.h"
class CreatureProperties;

class CreaturePropertyDepletable : public CreaturePropertyAttribute
{
  public:
    CreaturePropertyDepletable(void *, void *);
    CreaturePropertyDepletable(const CreaturePropertyDepletable &, void *);
    CreaturePropertyDepletable(void *, int);
    virtual ~CreaturePropertyDepletable()
    {
    }
    virtual void vf00();
    virtual void *Clone(void *);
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
    virtual void WriteToSave(void *);
    virtual void ReadFromSave(void *);
    virtual void ClearModified();
    static int s_saveTemplate;
    static void DefineSaveStruct(void *, void *);
    float current, currentAsCleared;
    int regenerationPropertyNonCombat, regenerationPropertyNonCombatAsCleared;
    int regenerationPropertyCombat, regenerationPropertyCombatAsCleared;
    bool noRegeneration;
    float minimumCurrent;
};
