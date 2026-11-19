// Candidate for 0x00840D70 Console::Console::SetDisabled. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Console {
class Console {
public:
    int pad0[0x138 / 4];
    bool unk138;
    void SetDisabled(bool disabled);
};
}

// FUNCTION: 0x00840D70
void Console::Console::SetDisabled(bool disabled)
{
    unk138 = disabled;
}
