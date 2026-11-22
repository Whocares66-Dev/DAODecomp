#include "InputMapper/Entry.h"
#pragma strict_gs_check(on)
#define wstring vc_wstring
#include <vector>
#undef wstring

template<> void std::_Fill(InputMapper::Entry*, InputMapper::Entry*, const InputMapper::Entry&);
template<> InputMapper::Entry* stdext::_Unchecked_move_backward(InputMapper::Entry*, InputMapper::Entry*, InputMapper::Entry*);

// Inserts copies of an input mapping entry into a vector.
// FUNCTION: 0x0087BD40 std::vector<InputMapper::Entry>::_Insert_n
template void std::vector<InputMapper::Entry>::_Insert_n(iterator, size_type, const InputMapper::Entry&);
