#include <string.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char buf[16];
    int unk10[3];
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
    virtual void LockLevel(int level, int *rect, Graphics::LockedRect *lr, int unused) = 0;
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

// FUNCTION: 0x005548C0
bool Graphics::Texture2D::ReadRect(int *rect, void *buffer, int level, int unused) {
    Graphics::Texture2D* self = this;
    int lvl = level;
    void* dst = buffer;
    Graphics::LockedRect lr;
    int lockRectBuf[4];
    int* lockRect = (int*)lockRectBuf;
    lockRect[1] = 0;
    lockRect[0] = 0;
    lockRect[3] = self->vf14();
    lockRect[2] = self->vf10();
    self->LockLevel(lvl, lockRect, &lr, 0);
    void* bits = lr.bits;
    if (bits == 0) {
        self->UnlockLevel(lvl);
        return false;
    }
    int pixel = (int)self->GetCurrentScene();
    int count = (rect[2] - rect[0] + 1) * pixel;
    std::wstring text;
    for (int y = rect[1]; y <= rect[3]; ++y) {
        char* src = (char*)bits + lr.pitch * y + rect[0] * pixel;
        char* dest = (char*)dst + (y - rect[1]) * count;
        memcpy(dest, src, count);
    }
    self->UnlockLevel(lvl);
    return true;
}

