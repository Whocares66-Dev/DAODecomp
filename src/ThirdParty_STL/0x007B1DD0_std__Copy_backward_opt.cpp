// Candidate for 0x007B1DD0 std::_Copy_backward_opt<std::pair<std::wstring,int>>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.
#include <utility>
#include <string>
#include <algorithm>
#include <iterator>

#pragma inline_depth(1)

// FUNCTION: 0x007B1DD0 std::_Copy_backward_opt
template std::pair<std::wstring,int>* __cdecl std::_Copy_backward_opt(std::pair<std::wstring,int>*, std::pair<std::wstring,int>*, std::pair<std::wstring,int>*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
