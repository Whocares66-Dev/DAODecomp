// Candidate for 0x00880C20 InputMapper::KeyWord::operator!=. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace InputMapper {
struct KeyWord {
    bool operator==(const unsigned int *other);
    bool operator!=(const unsigned int *other);
};
}

// FUNCTION: 0x00880C20
bool InputMapper::KeyWord::operator!=(const unsigned int *other)
{
    return !operator==(other);
}
