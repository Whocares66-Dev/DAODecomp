// Candidate for 0x00840D20 Console::Console::SetField_0x7C. Check: python tools/daocheck.py <this file>

namespace Console {
class Console {
public:
    int pad0[0x7C / 4];
    int unk7C;
    void SetField_0x7C(int value);
};
}

// FUNCTION: 0x00840D20
void Console::Console::SetField_0x7C(int value)
{
    unk7C = value;
}
