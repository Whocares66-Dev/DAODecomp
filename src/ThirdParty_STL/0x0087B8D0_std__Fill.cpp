#include <algorithm>
// The verified string layout also needs its out-of-line assignment declaration.
#define source source); wstring& operator=(const wstring& source
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)
#undef source
// FUNCTION: 0x0087B8D0 std::_Fill<InputMapper::Entry*,InputMapper::Entry>
template void std::_Fill(InputMapper::Entry*, InputMapper::Entry*, const InputMapper::Entry&);
