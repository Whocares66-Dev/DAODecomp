#include <windows.h>

class GImageInfoBaseImpl;

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    LONG refCount;
    int unk8, unkC;
};

class GTexture : public GRefCountBaseImpl {
public:
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10(GImageInfoBaseImpl*);
};

// Returns the object only when releasing its reference makes it deletable.
template<class T>
__forceinline T* ReleaseObject(T* object) {
    if (object) {
        if (InterlockedExchangeAdd(&object->refCount, -1) - 1)
            return 0;
    }
    return object;
}

class GImageInfoBaseImpl {
public:
    virtual void f0();
    virtual void f1();
    virtual void FUN_0090D540(int, int);
    void vfunction2(int, int);
    GTexture* unk4;
    void* unk8;
};

class GImageInfo : public GRefCountBaseImpl, public GImageInfoBaseImpl {};

// Updates the image and releases its attached texture when appropriate.
// FUNCTION: 0x0090D540
void GImageInfoBaseImpl::FUN_0090D540(int a, int b) {
    GImageInfoBaseImpl::vfunction2(a, b);
    if (unk4 && b == 1 && !unk8) {
        GImageInfoBaseImpl* image = static_cast<GImageInfo*>(this) ? this : 0;
        unk4->f10(image);
        GTexture* texture = unk4;
        delete ReleaseObject(texture);
        unk4 = 0;
    }
}
