#include "../../include/InputMapper/KeyWord.h"

class InputWord {
public:
    unsigned int* StripModifiers(unsigned int* out) const;
private:
    unsigned int word;
};

// From src/Input/0x00880790_InputMapper_KeyWord_KeyWord.cpp
// FUNCTION: 0x00880790
InputMapper::KeyWord::KeyWord(const unsigned int *first, const unsigned int *second)
{
    word = *first;
    state = *second;
}

// From src/Input/0x008807B0_InputMapper_KeyWord_StripModifiers.cpp
// FUNCTION: 0x008807B0
void * InputMapper::KeyWord::StripModifiers(void *out)
{
    unsigned int tmp;
    InputMapper::KeyWord *k = (InputMapper::KeyWord *)out;
    k->InputMapper::KeyWord::KeyWord(((InputWord *)this)->StripModifiers(&tmp), &state);
    return out;
}

// From src/Input/0x00880BE0_InputMapper_KeyWord_operator.cpp
// FUNCTION: 0x00880BE0
int InputMapper::KeyWord::operator<(const unsigned int *other) const
{
    if (word == other[0]) {
        return state < other[1];
    }
    return word < other[0];
}

// From src/Input/0x00880C00_InputMapper_KeyWord_operator.cpp
// FUNCTION: 0x00880C00
int InputMapper::KeyWord::operator==(const unsigned int *other) const
{
    if (word == other[0] && state == other[1]) {
        return 1;
    }
    return 0;
}

// From src/Input/0x00880C20_InputMapper_KeyWord_operator.cpp
// FUNCTION: 0x00880C20
bool InputMapper::KeyWord::operator!=(const unsigned int *other)
{
    return !operator==(other);
}
