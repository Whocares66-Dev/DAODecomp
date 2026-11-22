// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <windows.h>
#define State GASEnvironmentState
#define GFxLogConstants GASEnvironmentLogConstants
#define GFxLogBase GASEnvironmentLogBase
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#undef GFxLogBase
#undef GFxLogConstants
#undef State
#include "GASFnCall.h"  // verified class header (tools/adopt.py)

class RefObj {
public:
    char* text;
    int unk4, unk8;
    int refs;
    void FUN_009802B0() throw();
};

class FUN_009803E0Receiver {
public:
    RefObj* FUN_009803E0(const char*, int) throw();
};

class GASStringContext {
public:
    char pad[0x23c];
    FUN_009803E0Receiver receiver;
};

struct StringData {
    unsigned int sizeAndFlags;
    int unk4;
    volatile long refs;
    char text[1];
};

struct RCPtr {
    StringData* p;
    ~RCPtr() throw() {
        StringData* data = p;
        if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) {
            GMemory::Free(data);
        }
    }
    void FUN_0090F970(const char* text) throw();
};

int** __fastcall FUN_0090F280(int** p) throw();

struct GString {
    const char** p;
    ~GString() throw();
};

bool __fastcall FUN_00982E20(GASFnCall*, void*, int) throw();
struct FUN_00982E40 { void Run(const char*, int, int) throw(); };
GString* __fastcall FUN_00983980(const GASValue*, void*, GString*, GASEnvironment*, int) throw();
void __fastcall FUN_00983360(GASValue*) throw();
void __fastcall FUN_0091F990(void*) throw();
typedef void (__thiscall *ValueDestructor)(void*);
void __fastcall FUN_0041E120(void*) throw();
void __stdcall FUN_00402A20(void*, int, int, ValueDestructor) throw();
void __stdcall FUN_00416DA0(void*, int, int, ValueDestructor) throw();
struct ValueStorage { int words[4]; };

class GASPointObject {
public:
    void FUN_009C6730(GASStringContext** ctx, GASValue* values) throw();
};

class GASPointProto {
public:
    static void toString(GASFnCall* fn);
};

// FUNCTION: 0x009C6D80
void GASPointProto::toString(GASFnCall* fn) {
    if (!((bool (__thiscall *)(GASFnCall*, int))FUN_00982E20)(fn, 16)) {
        ((FUN_00982E40*)fn)->Run("Point", 0, 0);
        return;
    }
    if (((char*)fn->unk08)) {
        GASPointObject* point = (GASPointObject*)(((char*)fn->unk08) - 0x10);
        if (point) {
            ValueStorage vals[2];
            FUN_00402A20(vals, 16, 2, (ValueDestructor)FUN_0041E120);
            {
            point->FUN_009C6730(&(*(GASStringContext**)&((GASEnvironment*)fn->unk18)->unk78), (GASValue*)vals);
            GString strs[2];
            ((GString* (__thiscall *)(const GASValue*, GString*, GASEnvironment*, int))FUN_00983980)((GASValue*)&vals[0], &strs[0], ((GASEnvironment*)fn->unk18), 6);
            ((GString* (__thiscall *)(const GASValue*, GString*, GASEnvironment*, int))FUN_00983980)((GASValue*)&vals[1], &strs[1], ((GASEnvironment*)fn->unk18), 6);
            RCPtr buf;
            FUN_0090F280((int**)&buf);
            buf.FUN_0090F970("(x=");
            buf.FUN_0090F970(*strs[0].p);
            buf.FUN_0090F970(", y=");
            buf.FUN_0090F970(*strs[1].p);
            buf.FUN_0090F970(")");
            GASStringContext* ctx = (*(GASStringContext**)&((GASEnvironment*)fn->unk18)->unk78);
            unsigned int len = buf.p->sizeAndFlags & 0x7fffffff;
            const char* text = buf.p->text;
            RefObj* str = ctx->receiver.FUN_009803E0(text, len);
            ++*(volatile int*)&str->refs;
            GASValue* result = ((GASValue*)fn->unk04);
            if (result->type >= 5) {
                FUN_00983360(result);
            }
            result->type = 5;
            *(RefObj**)&result->pad[3] = str;
            ++*(volatile int*)&str->refs;
            if (--*(volatile int*)&str->refs == 0) {
                str->FUN_009802B0();
            }
            }
            FUN_00416DA0(vals, 16, 2, (ValueDestructor)FUN_0091F990);
        }
    }
}
