namespace Graphics {
class NativeTexture {
public:
    virtual void Slot0();
    virtual int GetType();
};

class Texture {
public:
    int pad0[2];
    bool ownsNative;
    bool pad9[3];
    NativeTexture* nativeTexture;
    int padC;
    int GetType();
};
}

// FUNCTION: 0x0053BF50
int Graphics::Texture::GetType()
{
    if (nativeTexture == 0) {
        return 0;
    }
    return nativeTexture->GetType();
}
