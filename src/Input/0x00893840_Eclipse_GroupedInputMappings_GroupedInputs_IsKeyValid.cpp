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
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)((int)last - (int)first >> 3); }
    T& checked(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned int i) { if (i < size()) return checked(i); return s_default; }
};
}

namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputs {
public:
    int pad0[0x3c];
    std::vector<Mapping> firstKeyMappings;
    std::vector<Mapping> secondKeyMappings;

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
        if (this->firstKeyMappings[i].valid != 0) {
            r = InputMapper::Get()->IsKeyValidForEntry(this->firstKeyMappings[i].key, key);
        } else {
            r = Input::Get()->IsKeyValidForBinding((int*)&this->firstKeyMappings[i].key, key);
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
        if (this->secondKeyMappings[i].valid != 0) {
            r = InputMapper::Get()->IsKeyValidForEntry(this->secondKeyMappings[i].key, key);
        } else {
            r = Input::Get()->IsKeyValidForBinding((int*)&this->secondKeyMappings[i].key, key);
        }
        if (this->anyMappingValid) {
            ok = ok || r;
        } else {
            ok = ok && r;
        }
    }
    return ok;
}
