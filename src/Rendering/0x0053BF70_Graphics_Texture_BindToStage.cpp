namespace Graphics {
class Texture {
public:
    int pad0[2];
    bool ownsNative;
    bool pad9[3];
    void* nativeTexture;
    void* overrideTexture;
    void BindToStage(int stage, void* driver);
};
}

// FUNCTION: 0x0053BF70
void Graphics::Texture::BindToStage(int stage, void* driver)
{
    if (nativeTexture != 0) {
        if (overrideTexture != 0) {
            void** vt = *(void***)driver;
            ((void (__thiscall*)(void*, void*, int))vt[71])(driver, overrideTexture, stage);
            return;
        }
        void** vt = *(void***)driver;
        ((void (__thiscall*)(void*, void*, int))vt[71])(driver, nativeTexture, stage);
    }
}
