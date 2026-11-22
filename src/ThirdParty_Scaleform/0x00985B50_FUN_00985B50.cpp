#include "GRefCountBaseImpl.h"

// These legacy headers each carry their own base declarations.
namespace ImageDescHeader {
#include "GFxTextImageDesc.h"
}
namespace HTMLImageTagDescHeader {
#include "GFxTextHTMLImageTagDesc.h"
}
using ImageDescHeader::GFxTextImageDesc;
using HTMLImageTagDescHeader::GFxTextHTMLImageTagDesc;

struct RefCountDispatch {
    void (__fastcall *addRef)(GRefCountBaseImpl*, int);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

template<class T>
struct GPtr {
    T* p;

    GPtr() : p(0) {}

    __forceinline GPtr& reset() {
        p = 0;
        return *this;
    }

    ~GPtr() {
        if (p) {
            GRefCountBaseImpl* base = reinterpret_cast<GRefCountBaseImpl*>(p);
            reinterpret_cast<RefCountDispatch*>(base->unk8)->release(base, 0);
        }
    }
};

typedef GPtr<GFxTextHTMLImageTagDesc> ImagePtr;

struct GFxTextFormat : GRefCountBaseImpl {
    int unk10, unk14;
    ImagePtr image;
    int unk1C, unk20, unk24;
    unsigned short unk28, flags;

    __forceinline unsigned char hasImage() const { return (flags >> 9) & 1; }
    GFxTextHTMLImageTagDesc* FUN_00985B50() const;
};

// Returns the stored HTML image tag descriptor when its format flag is set.
// FUNCTION: 0x00985B50
GFxTextHTMLImageTagDesc* GFxTextFormat::FUN_00985B50() const {
    return (hasImage() ? image : ImagePtr().reset()).p;
}
