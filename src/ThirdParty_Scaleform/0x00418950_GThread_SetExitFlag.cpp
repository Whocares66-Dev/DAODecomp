// Candidate for 0x00418950 GThread::SetExitFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)
unsigned int __fastcall FUN_004188F0(volatile long* value, void*, unsigned int mask);
long __fastcall FUN_00418920(volatile long* value, void*, long bits);

class GWaitable { public: virtual ~GWaitable(); int pad[4]; };
class GThread : public GWaitable, public GAcquireInterface {
public:
    volatile long unk18;
    void SetExitFlag(bool flag);
};

// FUNCTION: 0x00418950
void GThread::SetExitFlag(bool flag)
{
    if (flag)
        ((long (__thiscall *)(volatile long*, long))FUN_00418920)(&unk18, 0x10);
    else
        ((unsigned int (__thiscall *)(volatile long*, unsigned int))FUN_004188F0)(&unk18, 0xffffffef);
}
