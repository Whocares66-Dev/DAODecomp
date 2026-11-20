#include <windows.h>

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int mode) throw();
    int unk4;
    int unk8;
    int* unkC;
    virtual ~GRefCountBaseImpl() throw();
};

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

// FUNCTION: 0x00417550
GWaitable::GWaitable(bool createHandlers)
{
    SetRefCountMode(1);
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
