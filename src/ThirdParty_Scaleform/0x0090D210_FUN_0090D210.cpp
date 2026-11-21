#include <windows.h>
class GImageInfoBaseImpl;
class GTexture {
public:
    class ChangeHandler {
    public:
        virtual ~ChangeHandler();
        virtual void vf04(int, int);
        virtual bool vf08(void*);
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
    virtual void vf24();
    virtual void vf28(ChangeHandler*);
    LONG unk4;
};
// This function receives the secondary ChangeHandler subobject at +0x10.
// The stand-in describes that entry-point view; its texture is at +4.
class GImageInfoBaseImpl : public GTexture::ChangeHandler {
public:
    GTexture* unk4;
    void FUN_0090D210(int, int);
};
template<class T>
__forceinline T* ReleaseObject(T* object) {
    if (object) {
        if (InterlockedExchangeAdd(&object->unk4, -1) - 1)
            return 0;
    }
    return object;
}
// Notifies and releases the associated reference-counted object when the event is 2.
// FUNCTION: 0x0090D210
void GImageInfoBaseImpl::FUN_0090D210(int unused, int event)
{
    if (unk4 && event == 2) {
        unk4->vf28((GTexture::ChangeHandler*)((char*)this - 16 ? (char*)this - 16 + 16 : NULL));
        GTexture* p = unk4;
        delete ReleaseObject(p);
        unk4 = 0;
    }
}
