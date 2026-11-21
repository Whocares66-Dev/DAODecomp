namespace GMemory {
    void* __stdcall Alloc(unsigned size);
}

class GRefCountBaseImpl;
struct RefCountOps {
    void (__thiscall *add)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int unk4;
    RefCountOps* ops;
    int unkC;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {
public:
    virtual ~GRefCountBase();
};

struct GASGlobalContext;
struct Ptr {
    GRefCountBaseImpl* p;

    Ptr() throw() {}
    __forceinline Ptr& Init(GASGlobalContext*, unsigned) throw();
    __forceinline operator GRefCountBaseImpl*() const throw() { return p; }
    ~Ptr() throw() {
        if (p)
            p->ops->release(p, 0);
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

class GASObject;
struct GASGlobalContext {
    char pad0[0x270];
    Table table;
    char pad274[0x1c];
    GASObject* unk290;
    Ptr* FUN_00939640(Ptr*, unsigned) throw();
};

__forceinline Ptr& Ptr::Init(GASGlobalContext* env, unsigned key) throw() {
    return *env->FUN_00939640(this, key);
}

struct FUN_00982C80 {
    int pad0[4];
    void* Run(int*);
};

namespace Stub { void NoOp(); }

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

class GASObjectInterface {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int GetKind();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(Context*, void*, void*, unsigned char*);
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    virtual ~GASObject();
};

class GASFunctionObject : public GASObject {
public:
    int pad14[7];
    virtual ~GASFunctionObject();
};

class GASCFunctionObject : public GASFunctionObject {
public:
    int* unk30;
    GASCFunctionObject(int*) throw();
    virtual ~GASCFunctionObject();
};

class GASButtonCtorFunction : public GASCFunctionObject {
public:
    void operator delete(void*) throw() {}
    void* operator new(unsigned size) throw() { return Allocate(size); }
    GASButtonCtorFunction() throw() : GASCFunctionObject((int*)Stub::NoOp) {}
    virtual ~GASButtonCtorFunction();
};

class GASButtonProto : public GASObject {
public:
    int pad14[16];
    void operator delete(void*) throw() {}
    void* operator new(unsigned size) throw() { return Allocate(size); }
    GASButtonProto(int*, int, int) throw();
};

struct Params {
    int* type;
    GRefCountBaseImpl** obj;
};

// Creates the Button constructor and prototype and registers them in the global context.
// FUNCTION: 0x00972340
int* FUN_00972340(Unknown980BD0* __restrict target, GASGlobalContext* volatile input) {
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

    target->FUN_00980BD0((int)new GASButtonCtorFunction, 0);
    GASButtonProto* proto = new GASButtonProto(
        (int*)&context, (int)(GRefCountBaseImpl*)Ptr().Init(env, 1), (int)target);

    GRefCountBaseImpl* obj = proto;
    if (obj)
        obj->ops->add(obj);
    {
        tmp = obj;
        type = 9;
        f.params.type = &type;
        f.params.obj = &tmp;
        env->table.FUN_00928250(&f.params);
        if (tmp)
            tmp->ops->release(tmp, 0);
    }

    GASObject* global = env->unk290;
    __assume(global != 0);
    GASObjectInterface& slot = static_cast<GASObjectInterface&>(*global);
    unsigned char& flag = *(unsigned char*)&input;
    FUN_00982C80& helper = f.helper;
    slot.vf30(&context, (char*)env + 0x34,
        helper.Run(*(int* volatile*)&target), (flag = 0, &flag));
    if (*(unsigned char*)&helper >= 5)
        ((Value*)&helper)->FUN_00983360();
    if (obj)
        obj->ops->release(obj, 0);
    return *(int* volatile*)&target;
}


