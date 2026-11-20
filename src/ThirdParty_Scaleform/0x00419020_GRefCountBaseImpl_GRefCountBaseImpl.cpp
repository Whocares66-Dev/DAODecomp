#include <windows.h>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GRefCountBaseImpl {
public:
    int unk4;
    int unk8;
    int* unkC;
    virtual ~GRefCountBaseImpl() throw();
};

// FUNCTION: 0x00419020
GRefCountBaseImpl::~GRefCountBaseImpl() throw()
{
    int* ref = unkC;
    if (ref != 0) {
        *((char*)ref + 4) = 0;
        ref = unkC;
        --*ref;
        if (*ref == 0)
            GMemory::Free(ref);
    }
}
