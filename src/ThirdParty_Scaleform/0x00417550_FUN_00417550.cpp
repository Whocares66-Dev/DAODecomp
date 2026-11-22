#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

class GLock {
public:
    int unk0;
    int unk4;
    HANDLE volatile unk8;
    int unkC;
    int unk10;
    GLock(unsigned int spinCount) throw();
};

class GMemory {
public:
    static void* __stdcall Alloc(unsigned int size) throw();
};

struct HandlerArray {
    int state;
    int unk4;
    int unk8;
    unsigned int flags;
    GLock lock;
    int unk24[1];
    HandlerArray() throw() : unk4(0), unk8(0), flags(0), lock(0) { state = 1; }
    static void* operator new(size_t n) throw() { return GMemory::Alloc(0x24); }
    static void operator delete(void*) {}
};

// Constructs a GWaitable; optionally creates its handler array (refcount-mode 1).
class GWaitable : public GRefCountBaseImpl {
public:
    HandlerArray* handlers;
    GWaitable(bool createHandlers);
    virtual ~GWaitable() throw();
};

__forceinline void SetWaitableRefCountMode(GRefCountBaseImpl* waitable) throw()
{
    waitable->SetRefCountMode(1);
}

// FUNCTION: 0x00417550
GWaitable::GWaitable(bool createHandlers)
{
    SetWaitableRefCountMode(this);
    HandlerArray* h;
    if (createHandlers) {
        h = new HandlerArray;
    } else {
        h = 0;
    }
    handlers = h;
    if (h) {
        h->flags = (h->flags & 0x3fffffff) | 0x40000000;
    }
}
