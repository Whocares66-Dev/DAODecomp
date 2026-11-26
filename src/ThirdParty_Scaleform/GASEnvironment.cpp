#include "GASEnvironment.h"
#include <string.h>
#include <stdarg.h>
#include <stddef.h>

class GFxTarget {
public:
    virtual void v00();
    virtual void Log(int, const char*, va_list);
};
struct LogState { int unk0; GFxTarget* unk4; char pad8[2]; char unkA; char padB; const char* unkC; };
class GFxHolder {
public:
    char pad0[0xa4]; LogState* unkA4;
    GFxTarget* Forward();
};
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
// Formats and forwards an error message to the active log target.

struct GASValue {
    unsigned char type;
    unsigned char pad1, pad2, pad3; int data1, data2, data3;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00983360();
};
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);
struct Context;
struct VTable { void* pad[13]; bool (__thiscall *get)(void*, void*, void*, GASValue*); };
struct Interface { VTable* vtable; };
struct Manager { char pad[16]; Interface iface; };
struct Context { char pad[16]; int entries[160]; Manager* manager; };
struct Owner { char pad[0x78]; Context* context; };
// Reads a value from the context and converts or clears the result.

#define unk28 values.values[0].type
#define unk38 values.values[1].type
#define unk48 values.values[2].type
#define unk58 values.values[3].type
#define unk68 array.data
#define unk6c array.size
#define unk70 array.capacity
#define unka8 other.data
#define unkac other.size
#define unkb0 other.capacity
#define unkb4 entries.data
#define unkb8 entries.size
#define unkbc entries.capacity
#define unkc0 value.value.type
#define unkd8 data.data
#define unkdc data.size
#define unke0 data.capacity
// From src/ThirdParty_Scaleform/0x00930CF0_FUN_00930CF0.cpp

// FUNCTION: 0x00930CF0
bool GASEnvironment::IsVerboseActionErrors() const {
    typedef void* (__thiscall *Method)(void*);
    void* object = unk74;
    void* result = ((Method)(*(void***)object)[16])(object);
    return *((char*)result + 0xe8) == 0;
}

// From src/ThirdParty_Scaleform/0x0096C8C0_FUN_0096C8C0.cpp
// FUNCTION: 0x0096C8C0
GASEnvironment* GASEnvironment::vfunction1(unsigned char flags)
{
    this->GASEnvironment::~GASEnvironment();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x009333D0_FUN_009333D0.cpp
// FUNCTION: 0x009333D0
void __cdecl FUN_009333D0(GFxHolder* holder, const char* format, ...)
{
    char buf[256];
    va_list args;
    va_start(args, format);
    LogState* state = holder->unkA4;
    if (state) {
        if (state->unk4) {
            if (state->unkA) {
                strcpy_s(buf, 256, format);
                if (buf[strlen(buf)-1] == '\n')
                    buf[strlen(buf)-1] = 0;
                FUN_0090B0D0(buf, 256, "%s : %s\n", buf, state->unkC);
                state->unk4->Log(0x20, buf, args);
            } else {
                state->unk4->Log(0x20, format, args);
            }
        }
    } else if (holder->Forward()) {
        holder->Forward()->Log(0x20, format, args);
    }
    va_end(args);
}

// From src/ThirdParty_Scaleform/0x00933A40_FUN_00933A40.cpp
// FUNCTION: 0x00933A40
GASValue* __fastcall FUN_00933A40(Owner* self, void*, GASValue* result, int index) {
    GASValue value;
    value.type = 0;
    Context* ctx = self->context;
    Manager* manager = ctx->manager;
    
    if (manager->iface.vtable->get(&manager->iface, &self->context, &ctx->entries[index], &value) && (value.type == 8 || value.type == 11))
    { value.FUN_00983020(result, (unsigned int)self); }
    else
    { ((void (__thiscall *)(char*, void*, unsigned char))FUN_00980BA0)((char*)result, 0, 0); }
    if (value.type >= 5) value.FUN_00983360();
    return result;
}
