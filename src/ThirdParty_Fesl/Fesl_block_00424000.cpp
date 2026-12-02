#include "Physics/ISimulatable.h"
#include <new>
#include "Graphics/IMemoryFootprint.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "Fesl/Allocator.h"

void operator delete(void *);

struct FeslObject
{
    int pad0[3];
    unsigned short unk0C;
    void FUN_00424000(unsigned short value);
};

struct FeslUnknown
{
    int pad[3];
    unsigned short unkC;
    unsigned short unkE;
    void Set2(unsigned short value);
};

struct Logger
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void print(const char *);
    virtual void format(int, const char *, ...);
};
extern Logger *DAT_00c1d9e8;
struct TitleInfo
{
    int unk0, unk4, unk8, unkc;
    char unk10[0x20];
    char unk30[0x28];
    char unk58[0x10];
    char unk68[0x10];
    char unk78[10];
    bool unk82;
};
// Prints the title information through the global logger.

extern Fesl::Allocator *DAT_00C1D9E0;
extern void *PTR_FUN_00AE2668[];
struct Receiver
{
    void FUN_0041F530(void *);
    void FUN_004241F0();
};
static __forceinline int *Init(int *p)
{
    p[1] = 0;
    p[2] = 0;
    p[0] = (int)PTR_FUN_00AE2668;
    return p;
}
// Allocates and initializes a small object, then passes it to the receiver.

extern int DAT_00AE19D0;
typedef struct
{
    void *unk00;
    int unk04;
    short unk08;
    short pad0a;
    unsigned char *unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    unsigned char unk2c;
    char pad2d[3];
    int unk30;
    int unk34;
    int unk38;
    unsigned char unk3c;
    void *FUN_00424460(unsigned char *p, int value);
} FeslFields;
// Initializes fields and conditionally clears the output byte.

struct FUN_004244C0_Class
{
    void Init();
};
void FUN_0041F960();

// Forwards initialization, then installs the class vftable.

struct Node
{
    int pad0;
    int key;
    Node *next;
    int value;
};
struct Owner
{
    int pad0[5];
    unsigned count;
    int pad18[6];
    Node *head;
    int pad34[2];
    int FUN_00424530(int key, unsigned index);
};
void FUN_00420510(int count, const char *input, char *output); // 0x00420510, src/ThirdParty_Fesl/Base64.cpp
// Calls the helper for each node when the destination and index are valid.

namespace DirtySDK
{
void __cdecl TagFieldGetString(int, char *, int, const char *);
}
class TagFieldOwner
{
  public:
    int FUN_0041FC40(const char *key);
    __int64 FUN_00424630(const char *key, __int64 value);
};
// Reads a 64-bit value from a tag, retaining the default if absent.

struct UnnamedRecord
{
    const char *unk0;
    const char *unk4;
};
struct FUN_00424FC0_Type;
extern UnnamedRecord DAT_00BF17C8, DAT_00BF172C, DAT_00BF1738, DAT_00BF1744;
class FUN_00424FC0_Class
{
  public:
    FUN_00424FC0_Type *FUN_004209A0(UnnamedRecord *);
    FUN_00424FC0_Type *FUN_00424A80(const char *);
};
// Finds the record matching a name.

struct Arguments
{
    int a, b;
    volatile int c;
    int d, e, f;
};
typedef struct
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(int, Arguments *, int, int);
} Interface;
__forceinline Arguments *init(Arguments *p, int b)
{
    p->c = 0;
    p->a = 0;
    p->b = 0;
    p->d = 0;
    p->e = 0;
    p->f = 0;
    p->c = b;
    return p;
}
// Builds an argument block and forwards it through virtual slot 2.

struct FeslLogger
{
    virtual ~FeslLogger()
    {
    }
    virtual unsigned char vf1(int a, int b, int c);
    virtual void vf2(int a);
    virtual void vf3(int a);
    virtual void vf4(int a);
    virtual void vf5(int a);
    virtual void vf6(int a, const char *b, int c, int d, int e);
};
extern FeslLogger *g_feslLogger;

struct FeslStatic
{
    virtual ~FeslStatic()
    {
    }
};
static __forceinline FeslStatic *GetStatic()
{
    static FeslStatic s;
    return &s;
}

struct FeslSink
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(char *buf);
};

// From src/ThirdParty_Fesl/0x004244C0_FUN_004244C0.cpp
// FUNCTION: 0x004244C0
void FUN_004244C0_Class::Init()
{
    FUN_0041F960();
    *(int *)this = 0x00AE5558;
}

// From src/ThirdParty_Fesl/0x00424530_FUN_00424530.cpp
// FUNCTION: 0x00424530
int Owner::FUN_00424530(int key, unsigned index)
{
    if (head != 0)
    {
        if (key == 0 || index < count)
            return 0;
        {
            Node *node = head;
            do
            {
                Node *next = node->next;
                FUN_00420510(node->key, reinterpret_cast<const char *>(&node->value), reinterpret_cast<char *>(key));
                node = next;
            } while (node != 0);
            return key;
        }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00424EC0_FUN_00424EC0.cpp
// FUNCTION: 0x00424EC0
void __fastcall FUN_00424EC0(Interface *self, void *, int a, int b, int c, int d)
{
    Arguments args;
    self->slot2(a, init(&args, b), c, d);
}

// From src/ThirdParty_Fesl/0x00427710_FUN_00427710.cpp
// Formats a "verify ... failed" message and logs it.
// FUNCTION: 0x00427710
struct FeslVerify : FeslSink
{
    int FUN_00427710(int file, int line, int expr);
};
int FeslVerify::FUN_00427710(int p1, int p2, int p3)
{
    int buf[96];
    sprintf((char *)buf, "verify '%.128s' at %.128s:%ld failed\n", (char *)p1, (char *)p2, (long)p3);
    GetStatic();
    if (g_feslLogger->vf1(6, 0, 0))
    {
        GetStatic();
        g_feslLogger->vf6(p3, "", p2, p1, p1);
    }
    vf4((char *)buf);
    return 0;
}
