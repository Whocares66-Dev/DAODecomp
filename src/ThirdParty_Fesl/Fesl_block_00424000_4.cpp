#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdio.h>
#include "Fesl/Allocator.h"

extern int DAT_00AE1BA4;
extern "C" void *DAT_00ae16d4[];
extern unsigned int DAT_00c1da1c;
extern void *DAT_00c1da18;
extern void *DAT_00bf1dec;
int __cdecl atexit(void(__cdecl *func)(void));
void __cdecl FUN_00ad5350(void);

extern "C" int printf(const char *, ...);

extern Fesl::Allocator *DAT_00C1D9E0;
struct FeslObjBase
{
    virtual void f0();
    int a, b;
    FeslObjBase() : a(0), b(0)
    {
    }
};
struct FeslObj : FeslObjBase
{
    virtual void f0();
};
struct Holder
{
    void FUN_0041F4A0(FeslObj *o);
    void FUN_00424340();
};
static __forceinline void *FeslAlloc(int n)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(n, 0);
    return malloc(n);
}
inline void *operator new(size_t, void *p)
{
    return p;
}
// Allocates and initializes an object before passing it to the receiving
// object.

struct FeslObject2
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual unsigned f12();
};
struct FeslObject1
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual FeslObject2 *f5();
};
extern FeslObject1 *DAT_00C1DA08;
struct Node
{
    int size;
    int used;
};
struct FeslBlockList
{
    void FUN_0041FA20(size_t);
};
void __fastcall FUN_0041FB30(int *);
namespace DirtySDK
{
int __cdecl TagFieldSetString(void *, int, const char *, const char *);
}
struct FeslObject
{
    char pad0[12];
    void *unkC;
    int unk10;
    int unk14;
    char pad18[8];
    int unk20;
    char pad24[12];
    int unk30;
    Node *unk34;
    int unk38;
    unsigned FUN_0041F9C0(unsigned, unsigned);
    int FUN_004244D0(unsigned, unsigned);
    void FUN_00424690(const char *, const char *);
};
// Writes a string field, growing the backing block as needed.

struct FeslBufferOwner
{
    char pad0[4];
    char text[128];
    int pad84;
    int unk88;
    int unk8C;
    void Set(const char *, int, int);
};

struct FUN_004258F0
{
    unsigned *first;
    int unk4;
    unsigned *buffer;
    unsigned *end;
    unsigned capacity;
    FUN_004258F0(int param_1);
};

// Initializes an array-like buffer and links its 0x1c-byte records.

void *__stdcall FUN_00421550(size_t);
void __fastcall FUN_00425940(char **);
typedef void *(__thiscall *Allocate)(char **, size_t);
template <class T> __forceinline const T &maxval(const T &a, const T &b)
{
    return a < b ? b : a;
}
__forceinline char *copyRange(const char *first, const char *last, char *out)
{
    memmove(out, first, last - first);
    return out + (last - first);
}
// Appends a range of characters to the buffer.

struct FeslRecord
{
    int data[23];
};
// Copies a range of 92-byte records to the destination when it is non-null.

class TagFieldOwner
{
  public:
    int FUN_0041FC40(const char *);
    __int64 FUN_00424630(const char *, __int64);
};
namespace DirtySDK
{
void __cdecl TagFieldGetString(int, char *, int, const char *);
}
struct UserInfo
{
    char name[64];
    char unk40[16];
    __int64 unk50, unk58, unk60;
};
typedef struct
{
    unsigned count;
    TagFieldOwner *owner;
    bool FUN_00425C60(unsigned, UserInfo *);
} FeslState;
// Reads a user's name, identifiers and namespace from tag fields.

// Forwards to 0x00422500 with a zero fourth argument; the class of both is
// unknown (the exe's caller passes it in ecx).
class FUN_00425DA0_Class
{
  public:
    void FUN_00422500(void *param, int index, void *data, int count);
    void FUN_00425DA0(void *param, int index, void *data);
};

namespace Graphics
{
class MaterialParameterBlock
{
  public:
    void WriteParameter(void *param, void *src, unsigned int bytes);
    void WriteFloatParameter(void *param, void *src);
};
} // namespace Graphics

struct TagObject
{
    int Find(void *buffer);
};
struct FeslThing
{
    int pad0[2];
    const char *unk8;
    int pad0C[7];
    const char *unk28;
    int pad2C[7];
    TagObject *unk48;
    int FUN_00425DE0(const char *, int);
};
extern const char DAT_00AE1A84[];
namespace DirtySDK
{
int __cdecl TagFieldGetNumber(int value, int fallback);
}

struct FeslData
{
    char pad[0x3d];
};
void __fastcall FUN_0041F960(FeslData *);
struct FeslBuf
{
    int a0, a1, a2, a3, a4, a5;
    int unk18;
    int b0, b1, b2;
    int unk28;
    int c0, c1, c2, c3, c4;
    void Reset();
    void FUN_00424690(const char *, const char *);
    void *FUN_00424460(unsigned char *, int);
};
struct FeslFields : FeslBuf
{
};
struct FeslMessage
{
    char pad[0x20];
    int unk20;
};
struct FeslResult
{
    int unk0;
    struct
    {
        int v0;
        int v1;
        int v2;
        int v3;
        int v4;
        int v5;
        int v6;
        int v7;
        int v8;
        int v9;
        int v10;
        int v11;
        int v12;
        int v13;
        int v14;
        int v15;
        int v16;
        int v17;
        int v18;
        int v19;
        int v20;
        int v21;
        int v22;
        int v23;
        int v24;
        int v25;
        int v26;
        int v27;
        int v28;
        int v29;
        int v30;
        int v31;
        int v32;
        int v33;
        int v34;
        int v35;
        int v36;
        int v37;
        int v38;
        int v39;
        int v40;
        int v41;
        int v42;
        int v43;
        int v44;
        int v45;
        int v46;
        int v47;
        int v48;
        int v49;
        int v50;
        int v51;
        int v52;
        int v53;
        int v54;
        int v55;
        int v56;
        int v57;
        int v58;
        int v59;
        int v60;
        int v61;
        int v62;
        int v63;
        int v64;
        int v65;
        int v66;
        int v67;
        int v68;
        int v69;
        int v70;
        int v71;
        int v72;
        int v73;
        int v74;
        int v75;
        int v76;
        int v77;
        int v78;
        int v79;
        int v80;
        int v81;
        int v82;
        int v83;
        int v84;
        int v85;
        int v86;
        int v87;
        int v88;
        int v89;
        int v90;
        int v91;
        int v92;
        int v93;
        int v94;
        int v95;
        int v96;
        int v97;
        int v98;
        int v99;
        int v100;
        int v101;
        int v102;
        int v103;
        int v104;
        int v105;
        int v106;
        int v107;
        int v108;
        int v109;
        int v110;
        int v111;
        int v112;
        int v113;
        int v114;
        int v115;
        int v116;
        int v117;
        int v118;
        int v119;
        int v120;
        int v121;
        int v122;
        int v123;
        int v124;
        int v125;
        int v126;
        int v127;
        int v128;
    } text;
    void FUN_004229A0(FeslMessage *);
};
struct FeslListener
{
    virtual void f0();
    virtual void f1();
    virtual void f2(int, void *);
};
struct FeslContext
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(FeslFields *);
    char pad[0x33bc];
    FeslListener *unk33c0;
};
__forceinline void notify(FeslContext *c)
{
    c->unk33c0->f2(4, 0);
}
struct FeslHandler
{
    virtual FeslContext *f0();
    char pad[0xc];
    char unk10, unk11;
    void FUN_004274A0(FeslMessage *);
};

// From src/ThirdParty_Fesl/0x00425580_FUN_00425580.cpp
// FUNCTION: 0x00425580
void __fastcall FUN_00425580(unsigned char *self)
{
    self[4] = 0;
    *(int *)(self + 0x88) = 0;
    *(int *)(self + 0x8c) = 0;
    *(int *)(self + 0x90) = 0;
    *(int *)(self + 0x94) = 0;
    self[0xb8] = 0;
    self[0xdd] = 0;
    *(int *)(self + 0x9c) = 0;
    *(int *)(self + 0xa0) = 0;
    *(int *)(self + 0xa4) = 0;
    self[0xa8] = 0;
    *(int *)self = (int)&DAT_00AE1BA4;
}

// From src/ThirdParty_Fesl/0x00425BC0_FUN_00425BC0.cpp
// FUNCTION: 0x00425BC0
FeslRecord **FUN_00425BC0(FeslRecord **out, FeslRecord *first, FeslRecord *last, FeslRecord *dest)
{
    *out = dest;
    if (first != last)
    {
        do
        {
            if (dest)
                *dest = *first;
            ++first;
            ++dest;
        } while (first != last);
        *out = dest;
    }
    return out;
}

// From src/ThirdParty_Fesl/0x004274A0_FUN_004274A0.cpp
// Sends a memory check result and notifies the listener on the first response.
// FUNCTION: 0x004274A0
void FeslHandler::FUN_004274A0(FeslMessage *p)
{
    if (p->unk20 == 0)
    {
        FeslResult result;
        struct
        {
            int v0;
            int v1;
            int v2;
            int v3;
            int v4;
            int v5;
            int v6;
            int v7;
            int v8;
            int v9;
            int v10;
            int v11;
            int v12;
            int v13;
            int v14;
            int v15;
            int v16;
            int v17;
            int v18;
            int v19;
            int v20;
            int v21;
            int v22;
            int v23;
            int v24;
            int v25;
            int v26;
            int v27;
            int v28;
            int v29;
            int v30;
            int v31;
            int v32;
            int v33;
            int v34;
            int v35;
            int v36;
            int v37;
            int v38;
            int v39;
            int v40;
            int v41;
            int v42;
            int v43;
            int v44;
            int v45;
            int v46;
            int v47;
            int v48;
            int v49;
            int v50;
            int v51;
            int v52;
            int v53;
            int v54;
            int v55;
            int v56;
            int v57;
            int v58;
            int v59;
            int v60;
            int v61;
            int v62;
            int v63;
        } buf;
        FeslFields fields;
        result.FUN_004229A0(p);
        fields.FUN_00424460((unsigned char *)&buf, 256);
        fields.Reset();
        fields.unk18 = 0x66737973;
        fields.FUN_00424690("TXN", "MemCheck");
        fields.FUN_00424690("result", (char *)&result.text);
        fields.unk28 = (unk11 != 0) + 3;
        f0()->f5(&fields);
        if (unk10 && !unk11)
            notify(f0());
        unk11 = 1;
        FUN_0041F960((FeslData *)&fields);
    }
}
