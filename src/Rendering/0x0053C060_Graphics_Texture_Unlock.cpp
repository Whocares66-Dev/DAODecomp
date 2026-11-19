namespace Graphics {
class Texture {
public:
    bool Unlock();
    int pad0[3];
    void* nativeTexture;
};
}

class NativeTexture {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual bool slot17();
};

// FUNCTION: 0x0053C060
bool Graphics::Texture::Unlock()
{
    if (nativeTexture == 0)
        return false;
    return ((NativeTexture*)nativeTexture)->slot17();
}
