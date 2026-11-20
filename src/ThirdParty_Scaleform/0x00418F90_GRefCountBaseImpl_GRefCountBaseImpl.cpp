// Candidate for 0x00418F90 GRefCountBaseImpl::GRefCountBaseImpl. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <windows.h>

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    int unk4;
    int unk8;
    int* unkC;
    virtual ~GRefCountBaseImpl() throw();
};

// FUNCTION: 0x00418F90
GRefCountBaseImpl::GRefCountBaseImpl()
{
    unkC = 0;
    if (*(volatile int*)&unk4 == 0x56471e89 && unk8 == (int)0x9fe1234a) {
        unk4 = 1;
        unk8 = 0xbf0dcc;
        return;
    }
    unk4 = 0;
    unk8 = 0xbf0dc4;
}
