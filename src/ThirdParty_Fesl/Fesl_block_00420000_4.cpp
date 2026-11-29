// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <intrin.h>
#include "Fesl/Allocator.h"

extern "C" int __cdecl printf(const char *, ...);
extern Fesl::Allocator *DAT_00C1D9E0;
extern char DAT_00C1D9ED;
extern void *DAT_00BF1080;
extern void *DAT_00BF1600;
extern const char *DAT_00BF1604;
extern int DAT_00BF1608;
extern void *DAT_00BF160C;
extern const char *DAT_00BF1610;
extern int DAT_00BF1614;
extern void *DAT_00BF1618;
extern const char *DAT_00BF161C;
extern int DAT_00BF1620;
extern void *DAT_00BF1624;
extern const char *DAT_00BF1628;
extern int DAT_00BF162C;
extern void *DAT_00BF1630;
extern const char *DAT_00BF1634;
extern int DAT_00BF1638;
extern void *DAT_00BF163C;
extern const char *DAT_00BF1640;
extern int DAT_00BF1644;
extern void *DAT_00BF1648;
extern const char *DAT_00BF164C;
extern int DAT_00BF1650;
extern void *DAT_00BF1654;
extern const char *DAT_00BF1658;
extern int DAT_00BF165C;
extern void *DAT_00BF1660;
extern const char *DAT_00BF1664;
extern int DAT_00BF1668;
extern void *DAT_00BF166C;
extern const char *DAT_00BF1670;
extern int DAT_00BF1674;
extern void *DAT_00BF1678;
extern const char *DAT_00BF167C;
extern int DAT_00BF1680;
extern void *DAT_00BF1684;
extern const char *DAT_00BF1688;
extern int DAT_00BF168C;
extern void *DAT_00BF1690;
extern const char *DAT_00BF1694;
extern int DAT_00BF1698;
extern int DAT_00AE1A28;

#pragma pack(push, 1)
class FeslObject
{
  public:
    char pad0[0xb9];
    unsigned data[9];
    unsigned char active;
    unsigned char FUN_00420B70(unsigned *out);
};
#pragma pack(pop)

struct Node
{
    Node *next;
    Node *child;
    Node *parent;
};

// Detaches a node from its current parent and links it into another position.

struct FeslNode
{
    int unk0, unk4;
    FeslNode *unk8;
};
struct FeslAllocator
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void Free(void *, int);
};
extern FeslAllocator *DAT_00c1d9e0;
// Frees every linked node in each bucket and clears the bucket.

struct TagFieldOwner
{
    int FUN_0041FC40(const char *);
};
struct Fields
{
    TagFieldOwner *owner;
    int index;
};
namespace DirtySDK
{
int TagFieldGetString(int, char *, int, const char *);
int TagFieldGetNumber(int, int);
} // namespace DirtySDK
__forceinline bool ReadString(TagFieldOwner *owner, const char *key, char *out, int length)
{
    int value = owner->FUN_0041FC40(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, length, "");
        return true;
    }
    out[0] = 0;
    return false;
}
__forceinline int ReadNumber(TagFieldOwner *owner, const char *key, int def)
{
    int value = owner->FUN_0041FC40(key);
    return value ? DirtySDK::TagFieldGetNumber(value, def) : def;
}
// Reads the next error field and its error number.

struct InputTag
{
    int *FUN_0041FC40(const char *name);
};
namespace DirtySDK
{
int TagFieldGetNumber(int *field, int zero);
}
struct ZeroPair
{
    int a;
    int b;
};
struct TagNumber
{
    void *input;
    int value;
    int number;
    TagNumber *FUN_00421A30(void *input);
};
// Initializes a tag lookup and its numeric value from names.[].

// Stores its argument at +0, looks up the "personas.[]" tag field in it and
// records the field's number at +8 (0 when the lookup fails). Returns this.
// Class name is a placeholder: no evidence in the exe for the class itself.

namespace DirtySDK
{
int TagFieldGetNumber(void *tag, int index);
}

struct FeslTagHolder
{
    void *ptr; // +0
    int unk4;  // +4
    int count; // +8

    FeslTagHolder *FUN_00421AE0(void *p);
    void *FUN_0041FC40(const char *name); // address library has no name yet
};

struct TagField
{
    int FUN_0041FC40(const char *name);
};
namespace DirtySDK
{
int TagFieldGetNumber(int value, int defaultValue);
}
struct Result
{
    int value;
    TagField *field;
    Result *FUN_00421D00(TagField *);
};
// Initializes the value from the userInfo tag field.

namespace Fesl
{
struct FeslDateTime
{
    virtual void vf00();
    __forceinline FeslDateTime()
    {
    }
};
} // namespace Fesl
// Initializes date and time fields and their embedded polymorphic object.

namespace DirtySDK
{
int TagFieldGetNumber(void *tag, int dflt);
}

class FeslTagOwner
{
  public:
    void *FUN_0041fc40(const char *name);
};

class FeslChunkFlag
{
  public:
    FeslTagOwner *m_owner;
    int m_pad;
    bool m_flag;
    FeslChunkFlag(FeslTagOwner *owner);
};

namespace DirtySDK
{
int __cdecl TagFieldGetString(int, char *, int, const char *);
}
class FeslEnum
{
  public:
    void Init(int, const char *, const char *);
};
__forceinline bool readString(TagFieldOwner *owner, const char *key, char *out)
{
    int v = owner->FUN_0041FC40(key);
    if (v)
    {
        DirtySDK::TagFieldGetString(v, out, 32, "");
        return true;
    }
    out[0] = 0;
    return false;
}

namespace Fesl
{

class FeslBase_00AE5558
{
  public:
    virtual ~FeslBase_00AE5558()
    {
    }
    virtual void FUN_0041CF20() = 0;
    virtual void FUN_0041D080() = 0;
    virtual bool vf0C();

    static void operator delete(void *p)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};

class FeslUnknown_004224B0 : public FeslBase_00AE5558
{
  public:
    FeslUnknown_004224B0();
    virtual void FUN_0041CF20(); // 0x0041CF20
    virtual void FUN_0041D080(); // 0x0041D080
    // slot 3, 0x004137C0 (folded Stub::ReturnTrue)
    virtual bool vf0C()
    {
        return true;
    }
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x004215A0_FUN_004215A0.cpp
// FUNCTION: 0x004215A0
void __fastcall FUN_004215A0(void *owner, void *, void *p, int unused)
{
    if (p && p != *(void **)((char *)owner + 0x10))
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
}

// From src/ThirdParty_Fesl/0x00421FB0_FUN_00421FB0.cpp
// FUNCTION: 0x00421FB0
void *__fastcall FUN_00421FB0(char *p)
{
    *(volatile int *)(p + 0x20) = 0;
    *(volatile int *)(p + 0x24) = 0;
    *(volatile int *)(p + 0x28) = 0;
    ((volatile char *)p)[0x38] = 1;
    ((volatile char *)p)[0x39] = 1;
    *(short *)(p + 0x3a) = 0x7b2;
    ((Fesl::FeslDateTime *)(p + 0x34))->Fesl::FeslDateTime::FeslDateTime();
    p[0x3c] = 0;
    p[0x3d] = 0;
    p[0x3e] = 0;
    p[0] = 0;
    *(int *)(p + 0x30) = 0;
    p[0x40] = 0;
    return p;
}

// From src/ThirdParty_Fesl/0x00422100_FUN_00422100.cpp
// FUNCTION: 0x00422100
unsigned char *__fastcall FUN_00422100(unsigned char *p)
{
    *(int **)(p + 0x20) = &DAT_00AE1A28;
    p[0x28] = 0;
    p[0x48] = 0;
    *(int *)(p + 0x68) = 0;
    *(int *)(p + 0x24) = 0;
    p[0] = 0;
    return p;
}

// From src/ThirdParty_Fesl/0x00422120_FUN_00422120.cpp
// Reads the next achievement group name and attributes.
// FUNCTION: 0x00422120
bool __fastcall FUN_00422120(TagFieldOwner **self, void *, char *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiGrpDefs.%d.name", (int)self[1]);
    if (!readString(self[0], key, out))
        return false;
    sprintf(key, "achiGrpDefs.%d.attribs.{", (int)self[1]);
    ((FeslEnum *)(out + 32))->Init((int)self[0], key, "}");
    self[1] = (TagFieldOwner *)((int)self[1] + 1);
    return true;
}

// From src/ThirdParty_Fesl/0x004224B0_FUN_004224B0.cpp
// Scalar deleting destructor of FeslUnknown_004224B0 (vftable 0x00AE1A28, base
// 0x00AE5558, FESL operator delete).
// FUNCTION: 0x004224B0 Fesl::FeslUnknown_004224B0::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_004224B0::FeslUnknown_004224B0()
{
}

} // namespace Fesl
