// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/RankingService.h"

extern const char *DAT_00BF1AFC;

// Allocates and initializes a 12-byte FESL object.

struct TelemApi;
namespace DirtySDK
{
TelemApi *TelemApiCreate(int, int);
}
struct FeslRegistry;
struct FeslObject
{
    void FUN_004362B0(int);
    FeslObject *FUN_00428A90(FeslRegistry *);
};
struct FeslManager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual FeslObject *f14();
};
struct FeslConfig
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual int f28();
};
extern int DAT_00AE199C, DAT_00AE1A8C, DAT_00AE1C14, DAT_00AE1C48, DAT_00AE1C50;
struct FeslRegistry
{
    int pad[2];
    void *entries[16];
};
// Initializes telemetry and registers its interfaces.

extern const char DAT_00AE32B8[];
extern const char DAT_00AE32BC[];

struct FeslPacket
{
    void SetNumber(const char *, int);
};
typedef void(__thiscall *VirtualCall)(void *, FeslPacket *, int, int, int, int, int, int, int, int);
// Forwards arguments to a virtual function and records the LID and GID.

// Builds a request message with LID/GID/ALLOWED/PID and, if not allowed,
// REASON.

// Initializes a Fesl buffer and adds named parameters.

// Initializes the embedded FESL interfaces and their scalar state.

extern int DAT_00AE1790, DAT_00AE17E8, DAT_00AE1838, DAT_00AE1880, DAT_00AE1890, DAT_00AE18C0, DAT_00AE1944,
    DAT_00AE1948, DAT_00AE35FC, DAT_00AE5558;
struct FeslList
{
    void *vftable;
    char pad4[0x10];
    void *volatile unk14;
    char pad18[8];
    void *volatile unk20;
    char pad24[8];
    void FUN_0041F450();
};
void __fastcall FUN_0041F450(FeslList *);
// Resets embedded list state and object dispatch tables.

struct Logger
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Print(const char *);
    virtual void Log(int, const char *, ...);
};
extern const char DAT_00AE4158[];
struct Flags
{
    unsigned a : 3;
    unsigned b : 1;
};
__forceinline bool hasFlag(Flags *f)
{
    return f->b ? true : false;
}
struct TitleInfoImpl;
struct FrameworkParametersImpl;
struct Registrar;
struct Params;
void __fastcall FUN_004240E0(TitleInfoImpl *);
void __fastcall FUN_0041EB20(FrameworkParametersImpl *);
void __fastcall FUN_0041F640(Registrar *);
void __fastcall FUN_0041ECD0(Params *);
void __fastcall FUN_0041F250(void *);
// Prints the configuration sections to the global logger.

// From src/ThirdParty_Fesl/0x00428A90_FUN_00428A90.cpp
// FUNCTION: 0x00428A90
FeslObject *FeslObject::FUN_00428A90(FeslRegistry *registry)
{
    FeslObject *self = this;
    void *volatile *p = (void *volatile *)self;
    p[1] = (void *)&DAT_00AE1A8C;
    p[2] = (void *)&DAT_00AE199C;
    p[0] = (void *)&DAT_00AE1C50;
    p[1] = (void *)&DAT_00AE1C48;
    ((void **)p)[2] = (void *)&DAT_00AE1C14;
    ((volatile int *)p)[4] = 1;
    ((int *)p)[5] = 0;
    ((int *)p)[6] = 0;
    FeslConfig *config = (FeslConfig *)reinterpret_cast<FeslManager *>(DAT_00C1DA08)->f14();
    int size = config->f28();
    p[3] = DirtySDK::TelemApiCreate(size, 1);
    for (int i = 0; i < 16; ++i)
    {
        if (!registry->entries[i])
        {
            registry->entries[i] = (void *)(p + 1);
            break;
        }
    }
    reinterpret_cast<FeslObject *>(DAT_00C1DA20)->FUN_004362B0((int)(p + 2));
    return self;
}

const char *DAT_00BF1AFC;
int DAT_00AE1C50 = 4339360;
int DAT_00AE199C = 4312176;
int DAT_00AE1C14 = 4331008;
int DAT_00AE1C48 = 4330992;
int DAT_00AE1A8C = 4314176;
int DAT_00AE1790 = 9312214;
int DAT_00AE5558 = 4419312;
int DAT_00AE35FC = 4365040;
int DAT_00AE1890 = 9312214;
int DAT_00AE1838 = 9312214;
int DAT_00AE1880 = 9312214;
int DAT_00AE18C0 = 9312214;
int DAT_00AE1948 = 9312214;
int DAT_00AE1944 = 4312112;
int DAT_00AE17E8 = 9312214;
const char DAT_00AE4158[] = "\n%s\n";
