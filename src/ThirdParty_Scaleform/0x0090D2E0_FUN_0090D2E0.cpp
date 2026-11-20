class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    int unk4[3];
};
class GTexture {
public:
    class ChangeHandler {
    public:
        virtual void g();
        int unk4;
        ChangeHandler() : unk4(0) {}
    };
};
class GImageInfo : public GRefCountBaseImpl, public GTexture::ChangeHandler {
public:
    void* unk18;
    int unk1C, unk20;
    bool unk24;
    GImageInfo(void*, int, int, bool) throw();
    virtual ~GImageInfo() throw(); virtual void g();
};
// Initializes image information and retains the supplied object.
// FUNCTION: 0x0090D2E0
GImageInfo::GImageInfo(void* p, int a, int b, bool c) throw()

{
    if (p) (*(void (__thiscall ***)(void*))((char*)p + 8))[0](p);
    unk18 = p; unk1C = a; unk20 = b; unk24 = c;
}






