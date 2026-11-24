#include "ECBase/ECDynArray.h"
namespace Eclipse {
namespace GroupedInputMappings {
struct Mapping {
    char valid;
    char pad[3];
    unsigned int key;
};
}
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputs {
public:
    int pad0[0x3c];
    ECBase::ECDynArray<Mapping> firstKeyMappings;
    ECBase::ECDynArray<Mapping> secondKeyMappings;

    unsigned int keyWord0;
    unsigned int keyWord1;
    bool anyMappingValid;
    bool IsKeyValid(unsigned int* key);
};
}
}

class InputMapper {
public:
    static InputMapper* Get();
    bool IsKeyValidForEntry(unsigned int index, unsigned int* key);
};

class Input {
public:
    static Input* Get();
    bool IsKeyValidForBinding(int* index, unsigned int* key);
};

// FUNCTION: 0x00893840
bool Eclipse::GroupedInputMappings::GroupedInputs::IsKeyValid(unsigned int* key)
{
    bool ok = !this->anyMappingValid;
    unsigned int i = 0;
    for (; i < this->firstKeyMappings.size(); i++) {
        bool r;
        if ((*this->firstKeyMappings.GetOrDefault(i)).valid != 0) {
            r = InputMapper::Get()->IsKeyValidForEntry((*this->firstKeyMappings.GetOrDefault(i)).key, key);
        } else {
            r = Input::Get()->IsKeyValidForBinding((int*)&(*this->firstKeyMappings.GetOrDefault(i)).key, key);
        }
        if (this->anyMappingValid) {
            ok = ok || r;
        } else {
            ok = ok && r;
        }
    }
    i = 0;
    for (; i < this->secondKeyMappings.size(); i++) {
        bool r;
        if ((*this->secondKeyMappings.GetOrDefault(i)).valid != 0) {
            r = InputMapper::Get()->IsKeyValidForEntry((*this->secondKeyMappings.GetOrDefault(i)).key, key);
        } else {
            r = Input::Get()->IsKeyValidForBinding((int*)&(*this->secondKeyMappings.GetOrDefault(i)).key, key);
        }
        if (this->anyMappingValid) {
            ok = ok || r;
        } else {
            ok = ok && r;
        }
    }
    return ok;
}
