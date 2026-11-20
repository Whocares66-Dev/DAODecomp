#include <windows.h>

struct GImageInfoBaseImpl;
struct ImageResource {
    virtual ~ImageResource();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24(void*);
    LONG refs;
};
struct ImageSource {
    virtual void unk00();
    virtual void unk04();
    virtual ImageResource* unk08();
};
struct ChangeHandler {
    virtual void unk00();
    virtual void unk04();
    virtual bool unk08(ImageSource*);
};
struct GImageInfoBaseImpl {
    char pad0[0x10];
    ChangeHandler handler;
    ImageResource* resource;
    ImageResource* FUN_0090D160(ImageSource* source);
};
__forceinline void Release(ImageResource* p) { if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) delete p; }
// Creates and initializes a cached image resource using the supplied source.
// FUNCTION: 0x0090D160
ImageResource* GImageInfoBaseImpl::FUN_0090D160(ImageSource* source) {
    ImageResource* current = resource;
    if (current) return current;
    {
        ImageResource* p = source->unk08();
        ImageResource* old = resource;
        if (resource) Release(resource);
        resource = p;
        if (p) {
            if (handler.unk08(source)) { resource->unk24(&handler); }
            else { old = resource; if (resource) Release(resource); resource = 0; }
        }
    }
    return resource;
}

