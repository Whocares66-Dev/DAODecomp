// This header carries a second definition of the reference-count base.
namespace GlobalContextHeader {
#include "GASGlobalContext.h"
}
using GlobalContextHeader::GASGlobalContext;
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
namespace GMemory {
    void* __stdcall Alloc(unsigned size);
}

struct RefCountOps {
    void (__thiscall *add)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

struct Ptr {
    GRefCountBaseImpl* p;

    Ptr() throw() {}
    __forceinline Ptr& Init(GASGlobalContext*, unsigned) throw();
    __forceinline operator GRefCountBaseImpl*() const throw() { return p; }
    ~Ptr() throw() {
        if (p)
            ((RefCountOps*)p->unk8)->release(p, 0);
    }
};

struct Value {
    unsigned char type;
    unsigned char unk1;
    unsigned short unk2;
    int data[3];
    void FUN_00983360();
};

struct Context {
    GASGlobalContext* data;
    unsigned char flag;
};

struct Unknown980BD0 {
    void FUN_00980BD0(int, unsigned char);
};

struct Table {
    void FUN_00928250(void*);
};

Ptr* __fastcall FUN_00939640(void*, void*, Ptr*, unsigned);
__forceinline Ptr& Ptr::Init(GASGlobalContext* env, unsigned key) throw() {
    return *((Ptr* (__thiscall *)(void*, Ptr*, unsigned))FUN_00939640)(env, this, key);
}

struct FUN_00982C80 {
    int pad0[4];
    void* Run(int*);
};

void FUN_009BA730();

struct AllocationHeader {
    int unk0;
    int magic1;
    int magic2;
};

__forceinline void* Allocate(unsigned size) {
    void* p = GMemory::Alloc(size);
    if (p) {
        ((AllocationHeader*)p)->magic1 = 0x56471e89;
        ((AllocationHeader*)p)->magic2 = 0x9fe1234a;
    }
    return p;
}

class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
    virtual ~GASObject() throw();
    virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
};

class GASFunctionObject : public GASObject {
public:
    int pad14[6];
    virtual ~GASFunctionObject() throw();
};

class GASCFunctionObject : public GASFunctionObject {
public:
    int* unk30;
    GASCFunctionObject(int*) throw();
    virtual ~GASCFunctionObject() throw();
};

class GASColorCtorFunction : public GASCFunctionObject {
public:
    void operator delete(void*) throw() {}
    void* operator new(unsigned size) throw() { return Allocate(size); }
    GASColorCtorFunction() throw() : GASCFunctionObject((int*)FUN_009BA730) {}
    virtual ~GASColorCtorFunction() throw();
};

class GASColorProto : public GASObject {
public:
    int pad14[15];
    void operator delete(void*) throw() {}
    void* operator new(unsigned size) throw() { return Allocate(size); }
    GASColorProto(int*, int, int) throw();
};

struct Params {
    int* type;
    GRefCountBaseImpl** obj;
};

// Creates the color constructor and prototype and registers them in the global context.
// FUNCTION: 0x009BABA0
int* FUN_009BABA0(Unknown980BD0* __restrict target, GASGlobalContext* volatile input) {
    int type;
    GRefCountBaseImpl* tmp;
    struct Frame {
        Context context;
        Params params;
        FUN_00982C80 helper;
    } f;
    Context& context = f.context;
    GASGlobalContext* __restrict env = input;
    context.data = env;
    context.flag = 8;

    target->FUN_00980BD0((int)new GASColorCtorFunction, 0);
    GASColorProto* proto = new GASColorProto(
        (int*)&context, (int)(GRefCountBaseImpl*)Ptr().Init(env, 1), (int)target);

    GRefCountBaseImpl* obj = proto;
    if (obj)
        ((RefCountOps*)obj->unk8)->add(obj);
    {
        tmp = obj;
        type = 11;
        f.params.type = &type;
        f.params.obj = &tmp;
        ((Table*)&env->m270)->FUN_00928250(&f.params);
        if (tmp)
            ((RefCountOps*)tmp->unk8)->release(tmp, 0);
    }

    GASObject* global = (GASObject*)env->o290;
    __assume(global != 0);
    GASObjectInterface& slot = static_cast<GASObjectInterface&>(*global);
    unsigned char& flag = *(unsigned char*)&input;
    FUN_00982C80& helper = f.helper;
    typedef void (__thiscall *PropertyCall)(GASObjectInterface*, Context*, void*, void*, unsigned char*);
    PropertyCall* method = (flag = 0, *(PropertyCall**)&slot + 12);
    (*method)(&slot, &context, (char*)env + 0x3c,
        helper.Run(*(int* volatile*)&target), &flag);
    if (*(unsigned char*)&helper >= 5)
        ((Value*)&helper)->FUN_00983360();
    if (obj)
        ((RefCountOps*)obj->unk8)->release(obj, 0);
    return *(int* volatile*)&target;
}
