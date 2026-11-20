extern int g_graphicsDetailLevel;

namespace Graphics {

class Technique {
public:
    virtual void vf00();
    virtual void vf04();
    virtual unsigned char vf08(int mode);
};

class GraphicsDevice {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual Technique* vf2A();
};

class MaterialLogicBlock {
public:
    char pad0[0x14];
    void* technique14;
    bool flag18;
    int unk1C;
    unsigned char TestsPass(void* device);
};
}

// FUNCTION: 0x00507280
unsigned char Graphics::MaterialLogicBlock::TestsPass(void* device)
{
    unsigned char bl = 1;
    Graphics::Technique* t = ((Graphics::GraphicsDevice*)device)->vf2A();
    unsigned char noDetail = g_graphicsDetailLevel == 0;
    if (unk1C & 3) {
        if (unk1C & 2) {
            bl = (bl == noDetail) ? bl : (t->vf08(2) & 1);
        }
        if (unk1C & 1) {
            if (noDetail == 1) {
                return 0;
            }
            bl = bl & t->vf08(3);
        }
        if (bl == 0) {
            goto done;
        }
    }
    if (unk1C & 0x1c) {
        unsigned char r = 0;
        switch (g_graphicsDetailLevel) {
        case 3:
            r = ((unsigned)unk1C >> 2) & 1;
        case 2:
            r |= ((unsigned)unk1C >> 3) & 1;
        case 1:
            r |= ((unsigned)unk1C >> 4) & 1;
        }
        bl &= r;
    }
done:
    return bl;
}
