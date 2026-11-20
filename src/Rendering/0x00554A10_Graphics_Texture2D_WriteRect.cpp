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
class LockedRect {
public:
    LockedRect();
    int pitch;
    void* bits;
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
    virtual void LockLevel(int level, int *rect, LockedRect *lr, int unused) = 0;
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

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

// FUNCTION: 0x00554A10
bool Graphics::Texture2D::WriteRect(int *rect, void *buffer, int level, int unused) {
    int mip = level;
    int zero = 0;
    int area[4];
    LockedRect lr;
    area[1] = zero;
    area[0] = zero;
    area[3] = (vf14() >> mip) - 1;
    area[2] = (vf10() >> mip) - 1;
    LockLevel(mip, area, &lr, 0);
    void* bits = lr.bits;
    if (bits == 0) {
        UnlockLevel(mip);
        return false;
    }
    int scene = (int)GetCurrentScene();
    int count = (rect[2] - rect[0] + 1) * scene;
    int y = rect[1];
    if (y <= rect[3]) {
        do {
            memcpy((char*)bits + rect[0] * scene + y * lr.pitch,
                   (char*)buffer + (y - rect[1]) * count, count);
            ++y;
        } while (y <= rect[3]);
    }
    UnlockLevel(level);
    return true;
}

