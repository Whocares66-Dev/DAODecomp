#pragma once
#include <xutility>

class CreatureProperties;

class DerivedFunctionality
{
  public:
    virtual ~DerivedFunctionality()
    {
    } // slot 0, 0x00795970
    DerivedFunctionality(CreatureProperties *stats, int linkIndex);
    DerivedFunctionality(DerivedFunctionality *source, CreatureProperties *stats);
    float Evaluate();
    static float __cdecl Formula_Zero(CreatureProperties *properties); // 0x0083A430 (folded Stub::ReturnZeroFloat)
    static float Formula_Attack(CreatureProperties *volatile properties);
    static float Formula_Defense(CreatureProperties *volatile properties);
    static float Formula_ApBonus(CreatureProperties *volatile properties);
    static float __cdecl Formula_SpellPower(CreatureProperties *volatile properties);
    static float Formula_Health(CreatureProperties *volatile properties);
    static float Formula_ManaStamina(CreatureProperties *volatile properties);
    static float __cdecl Formula_ResistanceMind(CreatureProperties *properties);
    static float __cdecl Formula_ResistancePhysical(CreatureProperties *properties);
    int engineLink;            // +0x4
    CreatureProperties *owner; // +0x8
    bool evaluating;           // +0xC
};
