// Keep VC8's string alias separate from the verified header declaration.
#define wstring VC8WString
#include <vector>
#undef wstring
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0087BBC0 std::vector<InputMapper::Entry>::_Ufill
template InputMapper::Entry* std::vector<InputMapper::Entry>::_Ufill(InputMapper::Entry*, unsigned int, const InputMapper::Entry&);
