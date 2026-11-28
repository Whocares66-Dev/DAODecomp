// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
class FeslBuf
{
  public:
    void Reset();
    char pad[0x18];
};
class FeslObject : public FeslBuf
{
  public:
    char pad2[0x10];
    unsigned unk28;
    void FUN_00424580(unsigned, unsigned);
    void FUN_00424690(const char *, const char *);
};
namespace DirtySDK
{
int __cdecl NetConnStatus(int, int, void *, int);
}

#include <stdlib.h>
#include <Fesl/Allocator.h>

extern Fesl::Allocator *DAT_00C1D9E0;

namespace Fesl
{

class FeslUnknown_0042F830
{
  public:
    FeslUnknown_0042F830();
    virtual ~FeslUnknown_0042F830();

    static void operator delete(void *p)
    {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x0042DB70_FUN_0042DB70.cpp
// Builds a Fesl request with connection and group information.
// FUNCTION: 0x0042DB70
void __stdcall FUN_0042DB70(FeslObject *obj, unsigned port, unsigned intPort, void *callback, __int64 *groups,
                            unsigned count, int type, __int64 groupId)
{
    int bufData[16];
    char *buf = (char *)bufData;
    int keyData[64];
    char *key = (char *)keyData;
    obj->Reset();
    *(unsigned *)((char *)obj + 0x18) = 0x4547414d;
    obj->unk28 = 3;
    if (callback)
    {
        typedef void(__thiscall * Callback)(void *, FeslObject *, const char *, const char *);
        (*(Callback **)callback)[22](callback, obj, "R-U-", "");
    }
    obj->FUN_00424580((unsigned)"PORT", port);
    unsigned addr = DirtySDK::NetConnStatus('addr', 0, 0, 0);
    if (addr)
    {
        sprintf(buf, "%hu.%hu.%hu.%hu", addr >> 24, (unsigned char)(addr >> 16), (unsigned char)(addr >> 8),
                (unsigned char)addr);
        obj->FUN_00424580((unsigned)"R-INT-PORT", intPort);
        obj->FUN_00424690("R-INT-IP", buf);
    }
    if (groups && count > 0)
    {
        obj->FUN_00424580((unsigned)"GROUP.[]", count);
        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "GROUP.%i", i);
            sprintf(buf, "%I64d", groups[i]);
            obj->FUN_00424690(key, buf);
        }
    }
    if (groupId)
    {
        sprintf(buf, "%I64d", groupId);
        obj->FUN_00424690("R-GROUPID", buf);
    }
    if (type == 0)
        obj->FUN_00424690("PTYPE", "P");
    else if (type == 1)
        obj->FUN_00424690("PTYPE", "O");
}

// From src/ThirdParty_Fesl/0x0042FFB0_FUN_0042FFB0.cpp
// Scalar deleting destructor of FeslUnknown_0042F830 (vftable 0x00AE4968, slot
// 0; calls 0x0042F830).
// FUNCTION: 0x0042FFB0 Fesl::FeslUnknown_0042F830::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_0042F830::FeslUnknown_0042F830()
{
}

} // namespace Fesl
