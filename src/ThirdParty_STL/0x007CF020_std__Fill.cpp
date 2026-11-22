#include <algorithm>
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)

using EC::Cutscene::Actor::ClipRecord;

// FUNCTION: 0x007CF020 std::_Fill<EC.Cutscene.Actor.ClipRecord*,EC.Cutscene.Actor.ClipRecord>
template<> void std::_Fill(ClipRecord* first, ClipRecord* last, const ClipRecord& value)
{
    std::wstring& (std::wstring::* const assign)(const std::wstring&) = &std::wstring::operator=;
    for (; first != last; ++first) {
        (first->name.*assign)(value.name);
        (first->desc.*assign)(value.desc);
        first->f38 = value.f38;
        first->f3c = value.f3c;
        first->i40 = value.i40;
    }
}
