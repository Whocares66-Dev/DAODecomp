namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b);
};

class NativeTexture {
public:
    int pad0;
    IMemoryFootprint fp;
};

class Texture {
public:
    int pad0[1];
    bool ownsNative;
    bool pad9[3];
    NativeTexture* nativeTexture;
    int padC;
    virtual void CollectResourceFootprint(int arg);
    virtual ~Texture();
    virtual void GetMemoryFootprint(int* first, int* second);
};
}

// FUNCTION: 0x0053BFD0
void Graphics::Texture::GetMemoryFootprint(int* first, int* second)
{
    *second = 0;
    *first = 0x6c;
    if (nativeTexture != 0) {
        int b, a;
        nativeTexture->fp.GetMemoryFootprint(&a, &b);
        *first += a;
        *second += b;
    }
}
