// Candidate for 0x00840D60 Console::Console::SetViewportHeight. Check: python tools/daocheck.py <this file>

class ConsoleSub {
public:
    virtual void unkVf0();
    virtual void unkVf1();
    virtual void unkVf2();
    virtual void unkVf3();
    virtual void unkVf4();
    virtual void unkVf5();
    virtual void SetViewportHeight(int height);
};

namespace Console {
class Console {
public:
    int pad0[0x78 / 4];
    ConsoleSub* unk78;
    void SetViewportHeight(int height);
};
}

// FUNCTION: 0x00840D60
void Console::Console::SetViewportHeight(int height)
{
    unk78->SetViewportHeight(height);
}
