namespace GMemory {
    void* __stdcall Alloc(unsigned size) throw();
}

struct GASFnCall;
class GASObject;
class GASGlobalContext;
class GASValue;
struct GASString;

struct GASStringContext {
    GASGlobalContext* global;
    unsigned char version;
};

class GRefCountBaseImpl;
struct RefCountOps {
    void (__thiscall *add)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    unsigned unk4;
    RefCountOps* ops;
    int unkC;

    static __forceinline void* operator new(unsigned size) throw() {
        void* p = GMemory::Alloc(size);
        if (p) {
            unsigned* words = static_cast<unsigned*>(p);
            words[1] = 0x56471e89;
            words[2] = 0x9fe1234a;
        }
        return p;
    }
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GASObjectInterface {
public:
    virtual ~GASObjectInterface();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(GASStringContext*, GASString*, GASValue*, unsigned char*);
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {};
class GASFunctionObject : public GASObject {
    int unk14[7];
};

typedef void (*NativeFunction)(const GASFnCall&);
class GASCFunctionObject : public GASFunctionObject {
public:
    GASCFunctionObject(NativeFunction) throw();
    NativeFunction unk30;
};

void FUN_009A8030(const GASFnCall&);
class GASRectangleCtorFunction : public GASCFunctionObject {
public:
    __forceinline GASRectangleCtorFunction() throw() : GASCFunctionObject(FUN_009A8030) {}
    virtual ~GASRectangleCtorFunction();
};

struct GASFunctionRef {
    void FUN_00980BD0(GASFunctionObject*, unsigned char);
};

class GASRectangleProto : public GASObject {
    int unk14[14];
public:
    GASRectangleProto(GASStringContext*, GASObject*, GASFunctionRef*) throw();
};

struct PrototypeEntry {
    int* key;
    GASObject** object;
};

struct PrototypeTable {
    void FUN_00928250(PrototypeEntry*);
};

struct GASString { struct GASStringNode* node; };
template<class T> struct GPtr {
    T* p;
    __forceinline void release() {
        if (p)
            p->ops->release(p, 0);
    }
};

struct LookupPtr : GPtr<GASObject> {
    LookupPtr() throw() {}
    __forceinline GASObject* fetch(GASGlobalContext*, unsigned) throw();
    ~LookupPtr() throw() { release(); }
};

class GASGlobalContext {
public:
    char pad0[0x4c];
    GASString unk4C;
    char pad50[0x220];
    PrototypeTable prototypes;
    char pad271[0xf];
    GASObject* unk280;

    GPtr<GASObject>* FUN_00939640(GPtr<GASObject>*, unsigned) throw();
};

__forceinline GASObject* LookupPtr::fetch(GASGlobalContext* global, unsigned key) throw() {
    return global->FUN_00939640(this, key)->p;
}

class GASValue {
public:
    unsigned char type;
    int unk4[3];
    GASValue* FUN_00982C80(GASFunctionRef*);
    void FUN_00983360();
};

struct RegistrationLocals {
    GASStringContext strings;
    PrototypeEntry entry;
    GASValue value;
};

// Registers the Rectangle prototype and exposes its constructor on the global object.
// FUNCTION: 0x009A8930
GASFunctionRef* FUN_009A8930(GASFunctionRef* out, GASGlobalContext* volatile input) {
    GPtr<GASObject> held;
    RegistrationLocals locals;
    GASGlobalContext* global = input;
    locals.strings.global = global;
    locals.strings.version = 8;

    GASRectangleCtorFunction* ctor = new GASRectangleCtorFunction;
    out->FUN_00980BD0(ctor, 0);
    GASRectangleProto* proto = new GASRectangleProto(
        &locals.strings, LookupPtr().fetch(global, 1), out);

    if (proto)
        proto->ops->add(proto);
    held.p = proto;
    int key = 15;
    locals.entry.key = &key;
    locals.entry.object = &held.p;
    global->prototypes.FUN_00928250(&locals.entry);
    held.release();

    unsigned char flags = 0;
    global->unk280->vf30(&locals.strings, &global->unk4C,
                         locals.value.FUN_00982C80(out), &flags);
    if (locals.value.type >= 5)
        locals.value.FUN_00983360();
    if (proto)
        proto->ops->release(proto, 0);
    return out;
}

