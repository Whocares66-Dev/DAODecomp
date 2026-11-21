#include <windows.h>

class GRenderer;
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    LONG unk4;
    struct RefCountOps {
        void (__thiscall *addRef)(GRefCountBaseImpl*);
        void (__fastcall *release)(GRefCountBaseImpl*, int);
    }* unk8;
    int unkC;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GImage : public GRefCountBase<GImage> {};

class GTexture {
public:
    class ChangeHandler {
    public:
        virtual ~ChangeHandler();
        virtual void vf04(int, int);
        virtual bool vf08(GRenderer*);
    };
    virtual ~GTexture();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(ChangeHandler*);
    LONG unk4;
};

class GRenderer : public GRefCountBase<GRenderer> {
public:
    virtual void GetRenderCaps();
    virtual GTexture* CreateTexture();
};

class GImageInfoBase : public GRefCountBase<GImageInfoBase> {};
class GImageInfoBaseImpl : public GImageInfoBase, public GTexture::ChangeHandler {
public:
    virtual void vf04();
    virtual void vf08();
    GTexture* texture;
};
class GImageInfo : public GImageInfoBaseImpl {
public:
    GImage* image;
    int width, height;
    bool unk24;
    virtual GTexture* FUN_0090D460(GRenderer*);
};

// Return null when the reference remains live; otherwise return the object
// so the delete expression retains its own null check after inlining.
template<class T>
__forceinline T* ReleaseObject(T* object) {
    if (object) {
        if (InterlockedExchangeAdd(&object->unk4, -1) - 1)
            return 0;
    }
    return object;
}

// Creates a cached texture, connects its change handler, and releases an
// image marked for disposal after successful texture initialization.
// FUNCTION: 0x0090D460
GTexture* GImageInfo::FUN_0090D460(GRenderer* renderer) {
    GTexture* result = texture;
    if (result) return result;
    {
        if (!image) return result;
        GTexture* resource = renderer->CreateTexture();
        GTexture* old = texture;
        delete ReleaseObject(old);
        texture = resource;
        if (resource) {
            GTexture::ChangeHandler* handler = this;
            if (handler->vf08(renderer)) texture->vf24(handler);
            else {
                GTexture* old = texture;
                delete ReleaseObject(old);
                texture = 0;
            }
        }
        if (texture && unk24) {
            if (image) image->unk8->release(image, 0);
            image = 0;
        }
    }
    return texture;
}
