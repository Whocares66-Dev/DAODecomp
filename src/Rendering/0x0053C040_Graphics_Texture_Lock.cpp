namespace Graphics {

class NativeTexture {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual bool Lock(void* a, void* b, void* c, void* d);
};

class Texture {
public:
    int pad0[3];
    NativeTexture* nativeTexture;
    bool Lock(void* a, void* b, void* c, void* d);
};

}

// FUNCTION: 0x0053C040
bool Graphics::Texture::Lock(void* a, void* b, void* c, void* d)
{
    if (nativeTexture == 0)
        return false;
    return nativeTexture->Lock(a, b, c, d);
}
