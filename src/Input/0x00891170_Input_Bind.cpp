#include "ECBase/ECDynArray.h"
class InputBinding {
public:
    int unk0, unk4;
    unsigned char unk8, unk9;
    InputBinding(int key);
};
class Stub { public: int* CopyDword(int value); };
void __cdecl _invalid_parameter_noinfo();
class Input {
public:
    class Binding { public: int key, a, b; };
    ECBase::ECDynArray<Binding> bindings;
    void Bind(int* key, int input);
};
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
