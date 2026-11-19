// Candidate for 0x00880790 InputMapper::KeyWord::KeyWord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace InputMapper {
struct KeyWord {
    unsigned int word;
    unsigned int state;
    KeyWord(const unsigned int *first, const unsigned int *second);
};
}

// FUNCTION: 0x00880790
InputMapper::KeyWord::KeyWord(const unsigned int *first, const unsigned int *second)
{
    word = *first;
    state = *second;
}
