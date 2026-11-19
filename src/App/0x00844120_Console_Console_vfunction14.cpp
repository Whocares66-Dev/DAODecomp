// Candidate for 0x00844120 Console::Console::vfunction14. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Console {
class Console {
public:
    int pad0[0x13C / 4];
    int unk13C;
    void vfunction14(int value);
};
}

// FUNCTION: 0x00844120
void Console::Console::vfunction14(int value)
{
    this->unk13C = value;
}
