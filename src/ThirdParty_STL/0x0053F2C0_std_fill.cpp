#include <algorithm>

// The middle 16-byte aggregate is copied as four words; scalar floats
// before and after it use floating-point assignment.
struct Elem16 {
    int unk0, unk4, unk8, unkC;
};
struct Elem32 {
    float unk0, unk4;
    Elem16 unk8;
    float unk18, unk1C;

    Elem32& operator=(const Elem32& other) {
        unk0 = other.unk0;
        unk4 = other.unk4;
        unk8 = other.unk8;
        unk18 = other.unk18;
        unk1C = other.unk1C;
        return *this;
    }
};

// FUNCTION: 0x0053F2C0 std::_Fill<Elem32*,Elem32>
template void std::_Fill(Elem32*, Elem32*, const Elem32&);
