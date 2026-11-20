// Candidate for 0x006FE340 std::_List_const_iterator<unk_value>::operator++. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

// FUNCTION: 0x006FE340 std::list<unk_value>::_Const_iterator<0>::operator++
#include <list>
struct unk_value { int value; };
bool operator==(const unk_value&, const unk_value&);
bool operator<(const unk_value&, const unk_value&);
template class std::list<unk_value>;
