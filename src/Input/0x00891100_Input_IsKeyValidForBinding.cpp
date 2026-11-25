#include "Input.h"
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace InputWord {
unsigned int* __cdecl Validated(unsigned int* out, const unsigned int* unused, const unsigned int* word);
}

// FUNCTION: 0x00891100
int Input::IsKeyValidForBinding(int* index, unsigned int* word)
{
    unsigned int idx = *index;
    InputBinding* b;
    if (idx < bindings.InlineSize())
        b = &bindings.CheckedAt(idx);
    else
        b = (InputBinding*)&ECBase::ECDynArray<Input::Binding>::s_default;
    if (*word != 0) {
        if (*InputWord::Validated((unsigned int*)&word, (const unsigned int*)b->FirstKey((int*)&index), (const unsigned int*)word) == 0)
            return 0;
    }
    return 1;
}
