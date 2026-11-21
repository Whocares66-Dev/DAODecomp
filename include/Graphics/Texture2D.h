#pragma once
#include <string.h>
namespace General { class Token { public: virtual ~Token(); }; }
namespace Graphics {
class IMemoryFootprint { public: virtual ~IMemoryFootprint(); virtual void GetMemoryFootprint(int*, int*) = 0; };
class LockedRect { public: LockedRect(); int pitch; void* bits; };
class Texture2D;
class TextureInternal : public General::Token, public IMemoryFootprint {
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
    virtual void* GetCurrentScene() = 0;
    virtual void vf2C();
    virtual bool WriteLevel(void*, int, int);
    virtual bool ReadRect(int*, void*, int, int);
    virtual bool WriteRect(int*, void*, int, int);
    virtual bool CopyRectFrom(Texture2D*, int*, int*, int, int);
    virtual bool LockTopLevel(int*, int*, int*, void**);
    virtual bool UnlockTopLevel();
    virtual void vf48();
    virtual void CollectResourceFootprint() = 0;
    virtual void HasDeviceTexture() = 0;
    virtual ~TextureInternal() throw();
    TextureInternal();
    int pad8; int kind; int format; void* nativeTexture; int registeredMemory; bool flag1C; void* mutex;
};
class Texture2D : public TextureInternal {
public:
    Texture2D();
    virtual void LockLevel(int level, int* rect, LockedRect* lr, int unused) = 0;
    virtual void UnlockLevel(int level) = 0;
    virtual ~Texture2D() throw();
    virtual int vf10() = 0;
    virtual int vf14() = 0;
    virtual void vf24() = 0;
    virtual bool WriteLevel(void*, int, int);
    virtual bool ReadRect(int*, void*, int, int);
    virtual bool WriteRect(int*, void*, int, int);
    virtual bool CopyRectFrom(Texture2D*, int*, int*, int, int);
    virtual bool LockTopLevel(int*, int*, int*, void**);
    virtual bool UnlockTopLevel();
    void LockSystemCopy(int, int*, int*);
    void* systemCopy;
    int lockedSpan;
};
}
