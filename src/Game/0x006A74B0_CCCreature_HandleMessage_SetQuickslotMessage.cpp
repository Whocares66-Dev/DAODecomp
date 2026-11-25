#include "CResRef.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// best attempt, score 4 (0 = match), agy:gemini-4-neon: NAME: 0x00A2A2B0 CResRef::FromWString cannot be right because it is the non-inline constructor CResRef::CResRef(const std::wstring&). Evidence: (1) 0x00A2A2B0 itself returns this in eax with ret 4 (VC8 __thiscall ctor ABI); (2) in 0x006A74B0, declaring CResRef(const std::wstring&) directly gives 0 bytes differing (107/107 bytes exact match, score 4 solely from this name mismatch), emitting mov ecx,esp; mov [esp+0x50],esp and coalescing both $T slots into [ESP0+4] without push ecx; (3) wrapping a named CResRef::FromWString() in an inline ctor always adds push ecx/pop ecx and reorders mov [esp+0x4c],esp before mov ecx,esp (109 bytes, score 109). Also solved the call-order diff using SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::operator->() throw() { return Get(); }.
#include "SetQuickslotMessage.h"  // verified class header (tools/adopt.py)





// FUNCTION: 0x006A74B0
bool CCCreature::HandleMessage_SetQuickslotMessage(SetQuickslotMessage* m)
{
    stats->SetQuickslot(m->unk8, m->unkC, m->text10, CResRef(m->text2C));
    stats->RebuildQuickbar();
    stats->UpdateQuickbarUsable();
    return true;
}
