namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class TextureInternal : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual void Get();
    virtual void BindToStageIfValid() = 0;
    virtual void BindToStage() = 0;
    virtual int vf10();
    virtual int vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void * GetCurrentScene() = 0;
    virtual void vf2C();
    virtual bool WriteLevel(void*src, int level, int unused);
    virtual bool ReadRect(int *rect, void*buffer, int level, int unused);
    virtual bool WriteRect(int *rect, void*buffer, int level, int unused);
    virtual bool CopyRectFrom(void*srcTexture, int *srcRect, int *dstRect, int level, int unused);
    virtual bool LockTopLevel(int *width, int *height, int *pitch, void **bits);
    virtual bool UnlockTopLevel();
    virtual void vf48();
    virtual void CollectResourceFootprint() = 0;
    virtual void HasDeviceTexture() = 0;
    virtual ~TextureInternal();
    int pad8;
    int kind;
    int format;
    void* nativeTexture;
    int registeredMemory;
    bool flag1C;
    void* mutex;
};

class Texture2D : public Graphics::TextureInternal {
public:
    virtual void LockLevel() = 0;
    virtual void UnlockLevel(int level) = 0;
    virtual ~Texture2D();
    virtual int vf10() = 0;
    virtual int vf14() = 0;
    virtual void vf24() = 0;
    virtual bool WriteLevel(void*src, int level, int unused);
    virtual bool ReadRect(int *rect, void*buffer, int level, int unused);
    virtual bool WriteRect(int *rect, void*buffer, int level, int unused);
    virtual bool CopyRectFrom(void*srcTexture, int *srcRect, int *dstRect, int level, int unused);
    virtual bool LockTopLevel(int *width, int *height, int *pitch, void **bits);
    virtual bool UnlockTopLevel();
    void LockSystemCopy(int level, int *rect, int *lockedRect);
    void* systemCopy;
    int lockedSpan;
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x00554510
void Graphics::Texture2D::LockSystemCopy(int level, int *rect, int *lockedRect) {
    int size = (int)GetCurrentScene() * vf14() * vf10();
    if (systemCopy == 0) {
        systemCopy = operator_new(size);
    }
    lockedRect[0] = (int)GetCurrentScene() * vf10();
    int t1 = (int)GetCurrentScene() * rect[0] + rect[1] * lockedRect[0];
    lockedRect[1] = (int)systemCopy + t1;
    int s2 = (int)GetCurrentScene() * rect[0];
    int d = (rect[3] - rect[1]) * lockedRect[0] - s2;
    lockedSpan = ((int)GetCurrentScene() * rect[2] - lockedRect[0]) + d;
}
