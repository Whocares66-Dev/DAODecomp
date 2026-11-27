#pragma once
// SpellRimSlots: free functions (no this, no vftable, no RTTI; all cdecl) that
// keep the spell effect rim files loaded; signatures from the matched
// definitions (src/*/0x00706360..0x00707000). ReleaseAll 0x00706C00 has no
// matched definition yet (its arguments are not read).
namespace SpellRimSlots {
void Refresh();                      // 0x00706360
void WaitUntilLoaded(void *name);    // 0x00706390
void WaitForTemplateRim(void *name); // 0x007064F0
void ReleaseById(unsigned int id);   // 0x00706EF0
void OnScriptEvent(void *event);     // 0x00707000
} // namespace SpellRimSlots
