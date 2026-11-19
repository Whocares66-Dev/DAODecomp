// Candidate for 0x00840B30 Console::Console::ClearInput. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
class ECString {
public:
    int unk0;
    void Assign(void* value);
};
}

extern int DAT_00B190A4;

namespace Console {
class Console {
public:
    int pad0[0xf8 / 4];
    ECBase::ECString unkF8;
    void ClearInput();
};
}

// FUNCTION: 0x00840B30
void Console::Console::ClearInput()
{
    unkF8.Assign(&DAT_00B190A4);
}
