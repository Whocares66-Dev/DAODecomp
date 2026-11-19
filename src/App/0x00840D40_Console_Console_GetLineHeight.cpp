// Candidate for 0x00840D40 Console::Console::GetLineHeight. Check: python tools/daocheck.py <this file>

namespace Stub {
class Stub {
public:
    int GetDword_0x848();
};
}

namespace Console {
class ConsoleSub {
public:
    int unk0;
    Stub::Stub* unk4;
};

class Console {
public:
    int pad0[0x78 / 4];
    ConsoleSub* unk78;
    int GetLineHeight();
};
}

// FUNCTION: 0x00840D40
int Console::Console::GetLineHeight()
{
    if (unk78 != 0) {
        return unk78->unk4->GetDword_0x848();
    }
    return 0;
}
