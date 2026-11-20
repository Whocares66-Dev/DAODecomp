#include <algorithm>

namespace std {
struct wstring {
    int data[7];
    wstring& operator=(const wstring&);
};
}

struct Elem44 {
    std::wstring text;
    int unk1C;
    int unk20;
    int unk24;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2A;
    unsigned char unk2B;
};

// FUNCTION: 0x005EDC90 std::_Copy_opt<Elem44*,Elem44*>
void* force_copy = (Elem44*(*)(Elem44*, Elem44*, Elem44*))&std::copy<Elem44*, Elem44*>;
