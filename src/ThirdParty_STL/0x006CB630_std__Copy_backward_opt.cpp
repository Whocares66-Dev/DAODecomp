#include "../../include/StdWString.h"
namespace SaveLoadProxy { struct SaveEntry { std::wstring first; int unk1C, unk20, pad24, unk28, unk2C; std::wstring second; int tail; SaveEntry& operator=(const SaveEntry& o) { first = o.first; unk1C = o.unk1C; unk20 = o.unk20; unk28 = o.unk28; unk2C = o.unk2C; second = o.second; return *this; } }; }
namespace std {
template<class In, class Out> Out _Copy_backward_opt(In first, In last, Out destEnd) {
    while (first != last) { --last; --destEnd; *destEnd = *last; }
    return destEnd;
}}
// FUNCTION: 0x006CB630 std::_Copy_backward_opt<SaveLoadProxy::SaveEntry*,SaveLoadProxy::SaveEntry*>
template SaveLoadProxy::SaveEntry* std::_Copy_backward_opt(SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*);
