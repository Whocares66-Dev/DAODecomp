#pragma once
namespace ECBase { class ECString; }
class CScriptEvent;
// SpellRimSlots: free functions (no this, no vftable, no RTTI; all cdecl) that
// manage RIM resource archives (e.g. FormPackage::s_slots — 9 slots mapping
// ability id, template name, and RIM archive name — via ECResMan::IsRimRegistered
// / GetRimLoadState), NOT rim lighting. Signatures from the matched definitions
// in src/Resources/SpellRimSlots.cpp and SpellRimSlots_Lookup.cpp
// (0x00706360..0x00707000; ReleaseAll at 0x00706C00 is also matched in
// SpellRimSlots.cpp).
namespace SpellRimSlots
{
void Refresh();                      // 0x00706360
void WaitUntilLoaded(ECBase::ECString *name);    // 0x00706390
void WaitForTemplateRim(ECBase::ECString *name); // 0x007064F0
void ReleaseById(unsigned int id);   // 0x00706EF0
void OnScriptEvent(CScriptEvent *event);     // 0x00707000
} // namespace SpellRimSlots

// Free functions defined in SpellRimSlots.cpp, declared here once for all users.
namespace FormPackage
{
void ReleaseForAbility(int);
} // namespace FormPackage

namespace SpellRimSlots
{
void ReleaseAll();
} // namespace SpellRimSlots
