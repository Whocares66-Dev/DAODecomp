#include "Physics/IPhysicsTriggerReport.h"
#include "Physics/ISimulatable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include "Fesl/Allocator.h"

void operator delete(void *) throw();
extern Fesl::Allocator *DAT_00C1D9E0;
extern const char DAT_00AE1B1C[];
extern unsigned char DAT_00BF1DE8;

void __cdecl operator delete(void *) throw();

namespace Physics
{
}

extern "C" int __cdecl printf(const char *, ...);
class FeslObject
{
  public:
    void FUN_00436AA0(unsigned short);
};
class FeslUnknown
{
  public:
    void FUN_00436E40(const char *);
};
typedef unsigned(__thiscall *V0)(void *);
typedef unsigned(__thiscall *V1)(void *);
typedef bool(__thiscall *Next)(void *, unsigned *, char *, unsigned);
typedef void(__thiscall *Read)(void *, char *, char *, unsigned);
// Copies key/value entries into the destination object.

struct NetCrit;
namespace DirtySDK
{
void NetCritEnter(NetCrit *);
void NetCritLeave(NetCrit *);
} // namespace DirtySDK
struct FUN_0041DDF0_context
{
    int unk0;
    void(__cdecl *unk4)(int, char *);
    int unk8;
    int unkC;
    char *unk10;
    unsigned unk14;
    char unk18[1];
    void FUN_0041DDF0(unsigned);
};
extern "C" int __cdecl vsprintf(char *, const char *, va_list);
// Formats a message into a protected buffer and invokes its callback.

char *__cdecl strncpy(char *dst, const char *src, unsigned int count);
struct Buffer40
{
    char data[0x40];
    Buffer40 *FUN_0041E130(const char *src);
};

struct FUN_0041E300
{
    int pad0[2];
    int entries[16];
    void Remove(int value);
};

// Searches the 16 slots at +8 and clears the first slot equal to value.

namespace Fesl
{
class FeslDateTime
{
  public:
    int FUN_0041D590(char *, int *);
    int FUN_0041D9F0(int, int, int, int, int, int);
    int FUN_0041DA80(char *);
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x0041CF20_FUN_0041CF20.cpp
// FUNCTION: 0x0041CF20
int __fastcall FUN_0041CF20(void *self, void *, FeslObject *out)
{

    out->FUN_00436AA0(((V0)(*(void ***)self)[4])(self));
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    Fesl::Allocator *allocator = DAT_00C1D9E0;
    char *key = (char *)allocator->vf07_Allocate(((V1)(*(void ***)self)[6])(self), 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    allocator = DAT_00C1D9E0;
    char *value = (char *)allocator->vf07_Allocate(((V1)(*(void ***)self)[7])(self), 2);
    unsigned it = ((V1)(*(void ***)self)[18])(self);
    while (((Next)(*(void ***)self)[19])(self, &it, key, ((V1)(*(void ***)self)[6])(self)))
    {
        ((FeslUnknown *)out)->FUN_00436E40(key);
        ((Read)(*(void ***)self)[8])(self, key, value, ((V1)(*(void ***)self)[7])(self));
        ((FeslUnknown *)out)->FUN_00436E40(value);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(key, 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(value, 2);
    return *(int *)(*(char **)((char *)out + 4) + 0x414);
}

// From src/ThirdParty_Fesl/0x0041DA80_FUN_0041DA80.cpp
// Parses a date and applies its components after resolving the month.
// FUNCTION: 0x0041DA80
namespace Fesl
{
int FeslDateTime::FUN_0041DA80(char *text)
{
    char month[4] = {0};
    int e = 0, d = 0, c = 0, b = 0, a = 0;
    month[0] = 0;
    sscanf(text, "%3s-%02d-%4d %02d:%02d:%02d", month, &e, &d, &c, &b, &a);
    int result = FUN_0041D590(month, (int *)&text);
    if (result == 0)
        result = FUN_0041D9F0((int)text, e, d, c, b, a);
    return result;
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x0041E300_FUN_0041E300.cpp
// FUNCTION: 0x0041E300
void FUN_0041E300::Remove(int value)
{
    for (int i = 0; i < 16; ++i)
    {
        if (entries[i] == value)
        {
            entries[i] = 0;
            return;
        }
    }
}
