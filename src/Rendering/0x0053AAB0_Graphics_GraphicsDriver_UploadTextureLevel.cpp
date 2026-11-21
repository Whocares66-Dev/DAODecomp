#include "Graphics/LockedRect.h"  // verified class header (tools/adopt.py)
namespace Graphics {



class GraphicsDriver {
public:
    void UploadTextureLevel(void *texture, int level, void *box, void *source, unsigned int flags);
};

}

class UploadTextureStandIn {
public:
    virtual ~UploadTextureStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void LockLevel(int level, void *box, Graphics::LockedRect *out, unsigned int flags);
    virtual void UnlockLevel(int level);
    int pad[9];
    int size;
};

class UploadSourceStandIn {
public:
    int unk0;
    void *data;
};

extern "C" void * __cdecl memcpy(void *dst, const void *src, unsigned int count);

// FUNCTION: 0x0053AAB0
void Graphics::GraphicsDriver::UploadTextureLevel(void *texture, int level, void *box, void *source, unsigned int flags)
{
    UploadTextureStandIn *tex = (UploadTextureStandIn *)texture;
    LockedRect locked;
    tex->LockLevel(level, box, &locked, flags);
    memcpy(locked.bits, ((UploadSourceStandIn *)source)->data, tex->size);
    tex->UnlockLevel(level);
}
