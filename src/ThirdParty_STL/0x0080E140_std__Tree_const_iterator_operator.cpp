// Candidate for 0x0080E140 std::_Tree<std::wstring,RefHandle>::const_iterator::operator==. Check: python tools/daocheck.py <this file>
// A standard-library function: the real VC8 headers, the element type declared, instantiated.

#include <map>
#include <string>

struct RefHandle {
    int unk0;
};

// FUNCTION: 0x0080E140 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t>,RefHandle>>::const_iterator::operator==
template class std::map<std::wstring, RefHandle>;
