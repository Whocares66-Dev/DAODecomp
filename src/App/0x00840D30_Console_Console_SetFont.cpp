// Candidate for 0x00840D30 Console::Console::SetFont. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Console {
class Console {
public:
    int pad0[0x78 / 4];
    void* unk78;
    void SetFont(void* font);
};
}

// FUNCTION: 0x00840D30
void Console::Console::SetFont(void* font)
{
    unk78 = font;
}
