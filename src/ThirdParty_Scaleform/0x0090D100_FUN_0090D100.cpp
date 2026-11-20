#include <windows.h>
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    int unk4[3];
};
class GTexture;
struct GTexturePtr {
    GTexture* p;
    inline ~GTexturePtr() throw();
};
class GTexture {
public:
    class ChangeHandler {
    public:
        virtual void vf00();
        inline ~ChangeHandler() throw() {}
    };
    virtual ~GTexture();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual void vf1C(); virtual void vf20(); virtual void vf24(ChangeHandler*);
    virtual void vf28(ChangeHandler*);
    volatile LONG unk4;
    __forceinline void Release() {
        if (InterlockedExchangeAdd(&unk4, -1) - 1 == 0)
            delete this;
    }
};
inline GTexturePtr::~GTexturePtr() throw() {
    if (p) p->Release();
}
class GImageInfoBaseImpl : public GRefCountBaseImpl, public GTexture::ChangeHandler {
public:
    GImageInfoBaseImpl(GTexture*) throw();
    virtual ~GImageInfoBaseImpl() throw(); virtual void vf00();
    GTexturePtr tex;
};
// Destructor: unregisters the change handler from the texture and releases it.
// FUNCTION: 0x0090D100
GImageInfoBaseImpl::~GImageInfoBaseImpl() throw() {
    if (tex.p) tex.p->vf28(this);
}
