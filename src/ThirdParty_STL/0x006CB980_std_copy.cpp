#include <algorithm>
#include <string>
namespace SaveLoadProxy { struct SaveEntry { std::wstring first; int unk18,unk1C,unk20,unk24,unk28,unk2C; std::wstring second; }; }
// FUNCTION: 0x006CB980 std::_Copy_opt<SaveLoadProxy::SaveEntry*,SaveLoadProxy::SaveEntry*>
template SaveLoadProxy::SaveEntry* std::_Copy_opt(SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
