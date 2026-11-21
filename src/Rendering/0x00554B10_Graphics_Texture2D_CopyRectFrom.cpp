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
}

namespace Graphics {
class Texture2D;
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
    virtual bool CopyRectFrom(Texture2D*srcTexture, int *srcRect, int *dstRect, int level, int unused);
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
    virtual void LockLevel(int level, int *rect, LockedRect *out, unsigned mask) = 0;
    virtual void UnlockLevel(int level) = 0;
    virtual ~Texture2D() throw();
    virtual int vf10() = 0;
    virtual int vf14() = 0;
    virtual void vf24() = 0;
    virtual bool WriteLevel(void*src, int level, int unused);
    virtual bool ReadRect(int *rect, void*buffer, int level, int unused);
    virtual bool WriteRect(int *rect, void*buffer, int level, int unused);
    virtual bool CopyRectFrom(Texture2D*srcTexture, int *srcRect, int *dstRect, int level, int unused);
    virtual bool LockTopLevel(int *width, int *height, int *pitch, void **bits);
    virtual bool UnlockTopLevel();
    void* systemCopy;
    int lockedSpan;
};
}

// FUNCTION: 0x00554B10
bool Graphics::Texture2D::CopyRectFrom(Texture2D *srcTexture, int *srcRect, int *dstRect, int level, int unused) {
    LockedRect source;
    LockedRect destination;
    srcTexture->LockLevel(level, srcRect, &source, 2);
    const char* sourceBits = static_cast<const char*>(source.bits);
    srcTexture->UnlockLevel(level);
    if (sourceBits == 0) {
        return false;
    }

    LockLevel(level, dstRect, &destination, 0);
    char* destinationBits = static_cast<char*>(destination.bits);
    if (destinationBits == 0) {
        UnlockLevel(level);
        return false;
    }

    int sourcePitch = source.pitch;
    int destinationPitch = destination.pitch;
    int bytesPerUnit = (int)GetCurrentScene();
    int height = srcRect[3] - srcRect[1];
    int width = srcRect[2] - srcRect[0];
    if (format == 0x16 || format == 0x17 || format == 0x18 ||
        format == 0x19 || format == 0x1a || format == 0x28) {
        height /= 4;
        width /= 4;
    }

    for (int y = 0; y < height; ++y) {
        memcpy(destinationBits + y * destinationPitch,
               sourceBits + y * sourcePitch, width * bytesPerUnit);
    }
    UnlockLevel(level);
    return true;
}

