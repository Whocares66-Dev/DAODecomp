#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

void operator delete(void*);
extern void **DAT_00C1D9E0;
extern const char DAT_00AE1B1C[];
extern unsigned char DAT_00BF1DE8;

void __cdecl operator delete(void*);

namespace Physics {

}

extern "C" int __cdecl printf(const char*, ...);
class FeslObject { public: void FUN_00436AA0(unsigned short); };
class FeslUnknown { public: void FUN_00436E40(const char*); };
extern void** DAT_00C1D9E0;
typedef unsigned (__thiscall *V0)(void*);
typedef unsigned (__thiscall *V1)(void*);
typedef char* (__thiscall *Alloc)(void**, unsigned, int);
typedef void (__thiscall *Free)(void**, char*, int);
typedef bool (__thiscall *Next)(void*, unsigned*, char*, unsigned);
typedef void (__thiscall *Read)(void*, char*, char*, unsigned);
// Copies key/value entries into the destination object.

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0;
    int textureLoadWidth;
    int pad1;
    int textureLoadHeight;
    void SetTextureLoadSize(int width, int height);
};
}

struct NetCrit;
namespace DirtySDK { void NetCritEnter(NetCrit*); void NetCritLeave(NetCrit*); }
struct FUN_0041DDF0_context {
    int unk0;
    void (__cdecl *unk4)(int, char*);
    int unk8;
    int unkC;
    char* unk10;
    unsigned unk14;
    char unk18[1];
    void FUN_0041DDF0(unsigned);
};
extern "C" int __cdecl vsprintf(char*, const char*, va_list);
// Formats a message into a protected buffer and invokes its callback.

char* __cdecl strncpy(char* dst, const char* src, unsigned int count);
struct Buffer40 {
    char data[0x40];
    Buffer40* FUN_0041E130(const char* src);
};

struct FUN_0041E300 {
    int pad0[2];
    int entries[16];
    void Remove(int value);
};

// Searches the 16 slots at +8 and clears the first slot equal to value.

// From src/ThirdParty_Fesl/0x0041CBD0_FUN_0041CBD0.cpp
// FUNCTION: 0x0041CBD0
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CC30_FUN_0041CC30.cpp
// FUNCTION: 0x0041CC30
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CEC0_FUN_0041CEC0.cpp
// FUNCTION: 0x0041CEC0
void __stdcall FUN_0041CEC0(void *p, int unused)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        ((void (__thiscall **)(void **, void *, int))(*DAT_00C1D9E0))[8](DAT_00C1D9E0, p, 0);
    else
        free(p);
}

// From src/ThirdParty_Fesl/0x0041CF20_FUN_0041CF20.cpp
// FUNCTION: 0x0041CF20
int __fastcall FUN_0041CF20(void* self, void*, FeslObject* out) {

 out->FUN_00436AA0(((V0)(*(void***)self)[4])(self));
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void** allocator = DAT_00C1D9E0;
 char* key = ((Alloc*)(*allocator))[7](allocator, ((V1)(*(void***)self)[6])(self), 2);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 allocator = DAT_00C1D9E0;
 char* value = ((Alloc*)(*allocator))[7](allocator, ((V1)(*(void***)self)[7])(self), 2);
 unsigned it = ((V1)(*(void***)self)[18])(self);
 while (((Next)(*(void***)self)[19])(self, &it, key, ((V1)(*(void***)self)[6])(self))) {
   ((FeslUnknown*)out)->FUN_00436E40(key);
   ((Read)(*(void***)self)[8])(self, key, value, ((V1)(*(void***)self)[7])(self));
   ((FeslUnknown*)out)->FUN_00436E40(value);
 }
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 ((Free*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0,key,2);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 ((Free*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0,value,2);
 return *(int*)(*(char**)((char*)out+4)+0x414);
}

// From src/ThirdParty_Fesl/0x0041DD90_FUN_0041DD90.cpp
// FUNCTION: 0x0041DD90
void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    textureLoadWidth = height;
    textureLoadHeight = width;
}

// From src/ThirdParty_Fesl/0x0041DDB0_FUN_0041DDB0.cpp
// FUNCTION: 0x0041DDB0
void __fastcall FUN_0041DDB0(void* self, void*, const char* text)
{
    typedef void (__cdecl *Method)(void*, unsigned, const char*, const char*);
    (*(Method**)self)[5](self, strlen(text), DAT_00AE1B1C, text);
}

// From src/ThirdParty_Fesl/0x0041DEA0_FUN_0041DEA0.cpp
// FUNCTION: 0x0041DEA0
void FUN_0041DEA0(FUN_0041DDF0_context* ctx, unsigned size, const char* format, ...) {
    if (ctx->unk4) {
        DirtySDK::NetCritEnter((NetCrit*)ctx->unk18);
        if (size > ctx->unk14 || !ctx->unk10) ctx->FUN_0041DDF0(size);
        va_list args;
        va_start(args, format);
        vsprintf(ctx->unk10, format, args);
        ctx->unk4(ctx->unkC, ctx->unk10);
        DirtySDK::NetCritLeave((NetCrit*)ctx->unk18);
    }
}

// From src/ThirdParty_Fesl/0x0041DF70_FUN_0041DF70.cpp
// FUNCTION: 0x0041DF70
void __cdecl FUN_0041DF70(int unused, char* message)
{
    if (DAT_00BF1DE8 == 1 && *message != '\n') {
        __time64_t now;
        _time64(&now);
        char* t = asctime(_localtime64(&now)) + 11;
        t[strlen(t) - 5] = 0;
        printf("%s: %s", t, message);
    } else {
        printf("%s", message);
    }
    int n = strlen(message) - 1;
    if (n > 0 && message[n] == '\n') DAT_00BF1DE8 = 1;
    else DAT_00BF1DE8 = 0;
}

// From src/ThirdParty_Fesl/0x0041E010_FUN_0041E010.cpp
// FUNCTION: 0x0041E010
void __fastcall FUN_0041E010(char* p, void*, char* out)
{
    struct { int data[9]; } storage;
    char* buf = (char*)&storage;
    *out = 0;
    if (*p) {
        sprintf(buf, "/%s", p);
        strcat(out, buf);
        if (p[0x21]) {
            sprintf(buf, "/%s", p + 0x21);
            strcat(out, buf);
            if (p[0x42]) {
                sprintf(buf, "/%s", p + 0x42);
                strcat(out, buf);
            }
        }
    }
}

// From src/ThirdParty_Fesl/0x0041E130_FUN_0041E130.cpp
// FUNCTION: 0x0041E130
Buffer40* Buffer40::FUN_0041E130(const char* src) {
    if (this != (Buffer40*)src) {
        if (src == 0) {
            data[0] = 0;
        } else {
            strncpy(data, src, 0x40);
        }
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041E160_FUN_0041E160.cpp
// FUNCTION: 0x0041E160
int FUN_0041E160(unsigned value)
{
    switch (value)
    {
    case 1: return 0;
    case 2: return 1;
    case 4: return 2;
    case 8: return 3;
    case 16: return 4;
    case 32: return 5;
    case 64: return 6;
    default: return 0;
    }
}

// From src/ThirdParty_Fesl/0x0041E300_FUN_0041E300.cpp
// FUNCTION: 0x0041E300
void FUN_0041E300::Remove(int value)
{
    for (int i = 0; i < 16; ++i) {
        if (entries[i] == value) {
            entries[i] = 0;
            return;
        }
    }
}
