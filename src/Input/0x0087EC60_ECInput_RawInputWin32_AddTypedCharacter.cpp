// Candidate for 0x0087EC60 ECInput::RawInputWin32::AddTypedCharacter. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
    int unk0;
    int unk4;
    int unk8;
};
}

namespace ECInput {
class RawInputWin32 {
public:
    void AddTypedCharacter(unsigned short character);
    int pad0[0x140 / 4];
    std::vector<unsigned short> typedCharacters;
};
}

// FUNCTION: 0x0087EC60
void ECInput::RawInputWin32::AddTypedCharacter(unsigned short character)
{
    typedCharacters.push_back(character);
}
