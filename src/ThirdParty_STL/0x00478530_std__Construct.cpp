#include <memory>
#include <StdWString.h>

class LocString {
public:
    unsigned int resolved;
    unsigned int stringId;
    std::wstring text;
    unsigned int flags;
};

// FUNCTION: 0x00478530 std::_Construct<LocString,LocString>
template void std::_Construct<LocString, LocString>(LocString*, const LocString&);
