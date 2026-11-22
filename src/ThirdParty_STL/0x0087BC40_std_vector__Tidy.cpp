// Keep the VC8 string typedef separate from the verified header's string class.
#define wstring VC8WString
#include <vector>
#undef wstring
#include "InputMapper/Entry.h"

// FUNCTION: 0x0087BC40 std::vector<InputMapper::Entry>::_Tidy
template void std::vector<InputMapper::Entry>::_Tidy();
