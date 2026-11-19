#include <string.h>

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

__declspec(noinline) Graphics::LockedRect::LockedRect() { pitch = 0; bits = 0; }

// FUNCTION: 0x00554800
bool Graphics::Texture2D::WriteLevel(void *src, int level, int unused) {
    int width = vf10() >> level;
    int height = vf14() >> level;
    void *scene = GetCurrentScene();
    LockedRect lr;
    int rect[4];
    rect[1] = 0;
    rect[0] = 0;
    rect[3] = height;
    rect[2] = width;
    LockLevel(level, rect, &lr, 0);
    if (lr.bits == 0) {
        UnlockLevel(level);
        return false;
    }
    memcpy(lr.bits, src, (int)scene * height * width);
    UnlockLevel(level);
    return true;
}
