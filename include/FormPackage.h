#pragma once
class CCObject;
// FormPackage: free functions (no this, no vftable, no RTTI) over the table of
// shape-form rim slots (nine 0x40-byte slots, FormPackage::s_slots; each slot's
// ability id at +0 and a loaded flag at +0x38; the slot's rim is reference
// counted through RimRefCount). Signatures from the matched definitions
// (src/*/0x007064B0, 0x00706E70, 0x00706EB0, 0x00706F30).
namespace FormPackage
{
void WaitLoadedForAbility(int ability);          // 0x007064B0 (cdecl)
void AcquireForAbility(int ability);             // 0x00706E70
void ReleaseForAbility(int ability);             // 0x00706EB0 (cdecl)
void ReleaseForCreatureTemplate(CCObject *creature); // 0x00706F30 (cdecl)
} // namespace FormPackage
