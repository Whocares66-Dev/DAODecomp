#include <string>
#include <algorithm>
// FUNCTION: 0x0050DB60 std::_Copy_opt
std::wstring* (*force_copy)(std::wstring*, std::wstring*, std::wstring*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag) = &std::_Copy_opt<std::wstring*, std::wstring*>;
