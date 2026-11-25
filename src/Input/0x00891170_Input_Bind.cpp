#include "Input.h"
#include "Stub.h"

// FUNCTION: 0x00891170
void Input::Bind(int* key, int input)
{
    unsigned idx = (unsigned)*key;
    Binding* p;
    if (idx < bindings.size()) p = &bindings[idx];
    else p = &ECBase::ECDynArray<Binding>::s_default;
    int* value = ((Stub*)&key)->CopyDword(input);
    *p = *(Binding*)&InputBinding(*value);
}
