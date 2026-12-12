#pragma once

#include "ECBase/ECDynArray.h"

namespace Gff4
{
class BlockRef;
class RootedFile;
class Template;
} // namespace Gff4

class CResGFF;
class CreatureProperty;

class CreatureProperties : public ECBase::ECDynArray<CreatureProperty *>
{
  public:
    CreatureProperties();  // 0x00796AD0
    ~CreatureProperties(); // 0x00796A50
    __forceinline CreatureProperty **GetProperty(unsigned int index)
    {
        return At(index);
    }

    float GetTotal(unsigned int id);
    float GetBase(unsigned int id);                         // 0x006436B0
    float GetCurrent(unsigned int id);                      // 0x006437A0
    float GetModifier(unsigned int id);                     // 0x00643890
    int ForScript_GetCreaturePropertyType(unsigned int id); // 0x0066C770
    void SetBase(unsigned int id, float value);             // 0x0066C870
    void SetCurrent(unsigned int id, float value);          // 0x0066C960
    void SetModifier(unsigned int id, float value);         // 0x0071A620
    void AddCurrent(unsigned int id, float value);          // 0x0071A710
    void AddModifier(unsigned int id, float value);         // 0x0071A800
    void RegenerateAll(int elapsed);                        // 0x00795BA0
    void CloneDefaultProperties();                          // 0x00796170
    void ResetToDefaults();                                 // 0x00795C10
    void ClearAllModified();                                // 0x00795DA0

    void ResetToDefaultsFromTemplate(CResGFF *gff, unsigned int *structure);                       // 0x00795E20
    void Load(Gff4::BlockRef *saveStruct, bool isHero);                                            // 0x00795E30
    static void __cdecl LoadDefinitions();                                                         // 0x007964F0
    void LoadHeroicDefinitions(bool isHero);                                                       // 0x007966D0
    static void __cdecl RegisterSaveStructs(Gff4::Template *saveTemplate, Gff4::RootedFile *file); // 0x00796B50
    void WriteToSaveList(Gff4::BlockRef *list,
                         ECBase::ECDynArray<CreatureProperty *> *properties); // 0x00796CD0
    void DeleteHeroicStatList();                                              // 0x00796FF0
    void WriteToSave(Gff4::BlockRef *saveStruct, bool isHero);                // 0x00797000

    ECBase::ECDynArray<CreatureProperty *> heroicProperties;
    bool dirty;
    static ECBase::ECDynArray<CreatureProperty *> s_partyProperties;
    static ECBase::ECDynArray<CreatureProperty *> s_defaultProperties;
    static unsigned int s_defaultPropertyCount;
    static int s_instanceCount;
};
