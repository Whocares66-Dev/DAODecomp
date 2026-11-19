namespace Graphics {
class NativeTexture {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void Unk19(int arg);
};
}

namespace Graphics {
class Texture {
public:
    int pad0[1];
    bool ownsNative;
    bool pad9[3];
    Graphics::NativeTexture* nativeTexture;
    virtual ~Texture();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void CollectResourceFootprint(int arg);
};
}

// FUNCTION: 0x0053C020
void Graphics::Texture::CollectResourceFootprint(int arg)
{
    if (nativeTexture) {
        nativeTexture->Unk19(arg);
    }
}
