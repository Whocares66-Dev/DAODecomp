class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    GRefCountBaseImpl();
    void SetRefCountMode(int mode) throw();
};
class GLock { public: GLock(int spinCount) throw(); };
class GFxResourceWeakLib : public GRefCountBaseImpl {
public:
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    GLock unk14;
    int pad18[4];
    int unk28;
    GFxResourceWeakLib(int param);
    virtual ~GFxResourceWeakLib() throw();
};
// Initializes the weak resource library and its lock.
// FUNCTION: 0x0090BD30
GFxResourceWeakLib::GFxResourceWeakLib(int param) : GRefCountBaseImpl(), unk14(0) {
    unk28 = 0;
    SetRefCountMode(1);
    unk10 = param;
}




