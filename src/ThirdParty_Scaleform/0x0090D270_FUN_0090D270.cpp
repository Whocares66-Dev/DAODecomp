class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw() {}
    int pad[3];
};
class GTexture {
public:
    class ChangeHandler {
    public:
        ChangeHandler() throw() : unk4(0) {}
        virtual ~ChangeHandler();
        int unk4;
    };
};
struct GImage {
    int unk0, unk4;
    struct VTable { void (__thiscall *addRef)(GImage*) throw(); } *unk8;
};
class GImageInfo : public GRefCountBaseImpl, public GTexture::ChangeHandler {
public:
    GImageInfo(GImage*, bool) throw();
    virtual ~GImageInfo() throw();
    virtual void vf00();
    GImage* unk18;
    int unk1C, unk20;
    bool unk24;
};
// Initializes the image info and retains its image when present.
// FUNCTION: 0x0090D270
GImageInfo::GImageInfo(GImage* image, bool flag) throw() {
    if (image) image->unk8->addRef(image);
    unk18 = image;
    unk24 = flag;
    unk1C = 0;
    unk20 = 0;
}






