// best attempt, score 4 (0 = match), agy:gemini-4-neon: NAME: 0x00A2A2B0
// CResRef::FromWString cannot be right because it is the non-inline constructor
// CResRef::CResRef(const std::wstring&). Evidence: (1) 0x00A2A2B0 itself
// returns this in eax with ret 4 (VC8 __thiscall ctor ABI); (2) in 0x006A74B0,
// declaring CResRef(const std::wstring&) directly gives 0 bytes differing
// (107/107 bytes exact match, score 4 solely from this name mismatch), emitting
// mov ecx,esp; mov [esp+0x50],esp and coalescing both $T slots into [ESP0+4]
// without push ecx; (3) wrapping a named CResRef::FromWString() in an inline
// ctor always adds push ecx/pop ecx and reorders mov [esp+0x4c],esp before mov
// ecx,esp (109 bytes, score 109). Also solved the call-order diff using
// SmartData::Attribute::operator->() throw() { return Get(); }.
#include "CResRef.h"
#include "SetQuickslotMessage.h" // verified class header (tools/adopt.py)

class CCCreatureStats
{
  public:
    void SetQuickslot(unsigned int slot, int ability, std::wstring name, CResRef ref);
    void RebuildQuickbar();
    void UpdateQuickbarUsable();
};

namespace SmartData
{
class Attribute
{
  public:
    CCCreatureStats *Get() throw();
    CCCreatureStats *operator->() throw()
    {
        return Get();
    }
};
} // namespace SmartData

class CCCreature
{
  public:
    int pad0[0x7C4 / 4];
    SmartData::Attribute attribute;
    bool HandleMessage_SetQuickslotMessage(SetQuickslotMessage *m);
};

// FUNCTION: 0x006A74B0
bool CCCreature::HandleMessage_SetQuickslotMessage(SetQuickslotMessage *m)
{
    attribute->SetQuickslot(m->unk8, m->unkC, m->text10, reinterpret_cast<const ECBase::ECString &>(m->text2C));
    attribute->RebuildQuickbar();
    attribute->UpdateQuickbarUsable();
    return true;
}
