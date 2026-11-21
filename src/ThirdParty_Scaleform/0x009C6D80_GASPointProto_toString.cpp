// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <windows.h>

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

class GASEnvironment {
public:
    char pad[0x78];
    GASStringContext* context;
};

struct StringData {
    unsigned int sizeAndFlags;
    int unk4;
    volatile long refs;
    char text[1];
};

namespace GMemory {
    void __stdcall Free(void* ptr) throw();
}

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

class GASValue {
public:
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    RefObj* value;
    int pad8[2];

    GASValue() throw() { type = 0; }
    ~GASValue() throw();
    void FUN_00983360() throw();
    GString* FUN_00983980(GString* out, GASEnvironment* env, int precision) const throw();
};

class GASPointObject {
public:
    void FUN_009C6730(GASStringContext** ctx, GASValue* values) throw();
};

class GASFnCall {
public:
    int unk0;
    GASValue* result;
    char* object;
    char pad[0xc];
    GASEnvironment* env;

    bool FUN_00982E20(int) throw();
    void FUN_00982E40(const char*, int, int) throw();
};

class GASPointProto {
public:
    static void toString(GASFnCall* fn);
};

// FUNCTION: 0x009C6D80
void GASPointProto::toString(GASFnCall* fn) {
    if (!fn->FUN_00982E20(16)) {
        fn->FUN_00982E40("Point", 0, 0);
        return;
    }
    if (fn->object) {
        GASPointObject* point = (GASPointObject*)(fn->object - 0x10);
        if (point) {
            GASValue vals[2];
            point->FUN_009C6730(&fn->env->context, vals);
            GString strs[2];
            vals[0].FUN_00983980(&strs[0], fn->env, 6);
            vals[1].FUN_00983980(&strs[1], fn->env, 6);
            RCPtr buf;
            FUN_0090F280((int**)&buf);
            buf.FUN_0090F970("(x=");
            buf.FUN_0090F970(*strs[0].p);
            buf.FUN_0090F970(", y=");
            buf.FUN_0090F970(*strs[1].p);
            buf.FUN_0090F970(")");
            GASStringContext* ctx = fn->env->context;
            unsigned int len = buf.p->sizeAndFlags & 0x7fffffff;
            const char* text = buf.p->text;
            RefObj* str = ctx->receiver.FUN_009803E0(text, len);
            ++*(volatile int*)&str->refs;
            GASValue* result = fn->result;
            if (result->type >= 5) {
                result->FUN_00983360();
            }
            result->type = 5;
            result->value = str;
            ++*(volatile int*)&str->refs;
            if (--*(volatile int*)&str->refs == 0) {
                str->FUN_009802B0();
            }
        }
    }
}
