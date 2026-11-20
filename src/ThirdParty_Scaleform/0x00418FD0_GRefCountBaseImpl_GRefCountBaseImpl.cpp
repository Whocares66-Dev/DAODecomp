#include <windows.h>

class GRefCountImpl;

extern int PTR_NoOp_00bf0dc4;

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl(GRefCountImpl* a, GRefCountImpl* b);
    int unk4;
    int unk8;
    int* unkC;
    virtual ~GRefCountBaseImpl() throw();
};

// Constructor that takes the object from a caller (a second argument, or a no-op placeholder when it is null).
// FUNCTION: 0x00418FD0
GRefCountBaseImpl::GRefCountBaseImpl(GRefCountImpl* a, GRefCountImpl* b)
{
    unkC = 0;
    if (*(volatile int*)&unk4 == 0x56471e89 && unk8 == (int)0x9fe1234a) {
        unk4 = 1;
        unk8 = (int)a;
        return;
    }
    unk4 = 0;
    if (b == 0)
        b = (GRefCountImpl*)&PTR_NoOp_00bf0dc4;
    unk8 = (int)b;
}
