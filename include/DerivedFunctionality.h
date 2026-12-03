#pragma once
#include <xutility>

class CreatureProperties;

class DerivedFunctionality
{
  public:
    virtual ~DerivedFunctionality()
    {
    } // slot 0, 0x00795970
    DerivedFunctionality(void *stats, int linkIndex);
    DerivedFunctionality(void *source, void *stats);
    float Evaluate();
    static float __cdecl Formula_Zero(CreatureProperties *properties); // 0x0083A430 (folded Stub::ReturnZeroFloat)
    static float Formula_Attack(CreatureProperties *volatile properties);
    static float Formula_Defense(CreatureProperties *volatile properties);
    static float Formula_ApBonus(CreatureProperties *volatile properties);
    static float __cdecl Formula_SpellPower(CreatureProperties *volatile properties);
    static float Formula_Health(CreatureProperties *volatile properties);
    static float Formula_ManaStamina(CreatureProperties *volatile properties);
    static float __cdecl Formula_ResistanceMind(void *properties);
    static float __cdecl Formula_ResistancePhysical(void *properties);
    int engineLink;            // +0x4 own, 16 files
    CreatureProperties *owner; // +0x8 own, 3 files; also: void* owner (base-of-matched, 11
                               // files), CreatureProperties* owner (base-of-matched, 1 files),
                               // void * owner (used, 1 files)
    bool evaluating;           // +0xC own, 13 files; also: int evaluating (base-of-matched,
                               // 3 files)
};
