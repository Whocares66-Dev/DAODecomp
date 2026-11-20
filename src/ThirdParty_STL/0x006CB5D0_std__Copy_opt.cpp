#include <algorithm>
namespace std { struct wstring { int pad[6]; wstring& operator=(const wstring&); }; }
namespace SaveLoadProxy { struct SaveEntry { std::wstring first; int unk18, unk1C, unk20, unk24, unk28, unk2C; std::wstring second; int tail[2]; }; }
namespace std {
template<> SaveLoadProxy::SaveEntry* _Copy_opt<SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, random_access_iterator_tag>(SaveLoadProxy::SaveEntry* first, SaveLoadProxy::SaveEntry* last, SaveLoadProxy::SaveEntry* dest, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag) {
    if (first != last) {
        do {
            dest->first = first->first;
            dest->unk1C = first->unk1C;
            dest->unk20 = first->unk20;
            dest->unk28 = first->unk28;
            dest->unk2C = first->unk2C;
            dest->second = first->second;
            ++first; ++dest;
        } while (first != last);
    }
    return dest;
}
}
// FUNCTION: 0x006CB5D0 std::_Copy_opt<SaveLoadProxy::SaveEntry*,SaveLoadProxy::SaveEntry*>
