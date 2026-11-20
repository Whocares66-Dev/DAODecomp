#include <windows.h>
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    int unk4[3];
};
class GTexture {
public:
    class ChangeHandler { public: virtual void vf00(); };
    virtual ~GTexture();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual void vf1C(); virtual void vf20(); virtual void vf24(ChangeHandler*);
    volatile LONG unk4;
};
class GImageInfoBaseImpl : public GRefCountBaseImpl, public GTexture::ChangeHandler {
public:
    GImageInfoBaseImpl(GTexture*) throw();
    virtual ~GImageInfoBaseImpl(); virtual void vf00();
    GTexture* unk14;
};
// Retains a texture and registers this object's change handler.
// FUNCTION: 0x0090D0B0
GImageInfoBaseImpl::GImageInfoBaseImpl(GTexture* texture) throw() {
    if (texture) InterlockedExchangeAdd(&texture->unk4, 1);
    unk14 = texture;
    if (texture) texture->vf24(this);
}
