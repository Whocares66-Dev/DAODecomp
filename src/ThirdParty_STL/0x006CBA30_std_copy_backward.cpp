#include <algorithm>
namespace SaveLoadProxy { struct SaveEntry { int data[20]; }; }
namespace std {
template<> SaveLoadProxy::SaveEntry* __cdecl _Copy_backward_opt<SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, forward_iterator_tag>(SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x006CBA30 std::_Copy_backward_opt<SaveLoadProxy::SaveEntry*,SaveLoadProxy::SaveEntry*>
template SaveLoadProxy::SaveEntry* std::_Copy_backward_opt<SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*>(SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
