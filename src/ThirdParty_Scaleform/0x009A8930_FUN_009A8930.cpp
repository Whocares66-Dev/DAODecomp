namespace ContextHeader {
#include "GASGlobalContext.h"
}
using ContextHeader::GASGlobalContext;
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
namespace GMemory {
    void* __stdcall Alloc(unsigned size) throw();
}

struct GASFnCall;
class GASObject;


struct GASString;

struct GASStringContext {
    GASGlobalContext* global;
    unsigned char version;
};

struct RefCountOps {
    void (__thiscall *add)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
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
class GASFunctionObject : public GASObject {
    int unk14[6];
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
    int unk14[13];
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
            reinterpret_cast<RefCountOps*>(p->unk8)->release(p, 0);
    }
};

struct LookupPtr : GPtr<GASObject> {
    LookupPtr() throw() {}
    __forceinline GASObject* fetch(GASGlobalContext*, unsigned) throw();
    ~LookupPtr() throw() { release(); }
};

struct RegistrationObjectCalls {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void vf30(GASStringContext*, GASString*, GASValue*, unsigned char*);
};
struct RegistrationContextView {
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
    return reinterpret_cast<RegistrationContextView*>(global)->FUN_00939640(this, key)->p;
}

struct RegistrationValueOps {
    GASValue* FUN_00982C80(GASFunctionRef*);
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
        reinterpret_cast<RefCountOps*>(proto->unk8)->add(proto);
    held.p = proto;
    int key = 15;
    locals.entry.key = &key;
    locals.entry.object = &held.p;
    reinterpret_cast<PrototypeTable*>(&global->m270)->FUN_00928250(&locals.entry);
    held.release();

    unsigned char flags = 0;
    reinterpret_cast<RegistrationObjectCalls*>(reinterpret_cast<char*>(reinterpret_cast<RegistrationContextView*>(global)->unk280) + 0x10)->vf30(&locals.strings, &reinterpret_cast<RegistrationContextView*>(global)->unk4C,
                         reinterpret_cast<RegistrationValueOps*>(&locals.value)->FUN_00982C80(out), &flags);
    if (locals.value.type >= 5)
        locals.value.FUN_00983360();
    if (proto)
        reinterpret_cast<RefCountOps*>(proto->unk8)->release(proto, 0);
    return out;
}

