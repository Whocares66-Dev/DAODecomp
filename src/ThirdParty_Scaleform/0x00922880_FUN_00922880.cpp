class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int pad4; int pad8; int padC;
    GRefCountBaseImpl();
    void SetRefCountMode(int mode) throw();
};

class GFxState : public GRefCountBaseImpl {
public:
    int unk10;
    virtual ~GFxState() throw();
    __forceinline GFxState() : unk10(0x17) { SetRefCountMode(1); }
};

class GFxTextClipboard : public GFxState {
public:
    volatile int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    virtual ~GFxTextClipboard() throw();
    GFxTextClipboard();
};

// Initializes the text clipboard state and clears its fields.
// FUNCTION: 0x00922880
GFxTextClipboard::GFxTextClipboard()
{ unk14 = 0; unk18 = 0; unk1C = 0; unk20 = 0; unk24 = 0; }






