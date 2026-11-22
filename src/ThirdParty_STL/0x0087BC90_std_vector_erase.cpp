#define wstring vc_wstring
#include <vector>
#undef wstring
#include "InputMapper/Entry.h"
template __declspec(noinline) InputMapper::Entry* stdext::unchecked_copy(InputMapper::Entry*, InputMapper::Entry*, InputMapper::Entry*);
// FUNCTION: 0x0087BC90 std::vector<InputMapper::Entry>::erase
template std::vector<InputMapper::Entry>::iterator std::vector<InputMapper::Entry>::erase(iterator, iterator);
