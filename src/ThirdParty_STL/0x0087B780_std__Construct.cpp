#include <memory>
#include <StdWString.h>

namespace InputMapper {
struct Entry {
    unsigned int word;
    unsigned int state;
    std::wstring text;
    bool ignoreModifiers;
};
}

// FUNCTION: 0x0087B780 std::_Construct<InputMapper::Entry,InputMapper::Entry>
template void std::_Construct<InputMapper::Entry, InputMapper::Entry>(InputMapper::Entry*, const InputMapper::Entry&);
