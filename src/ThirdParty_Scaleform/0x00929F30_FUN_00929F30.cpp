// The context header carries its own legacy refcount declaration.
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

class GRefCountBaseImpl;
struct RefCountOps {
    void (__thiscall *add)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

// Preserve the allocation instrumentation used by the object hierarchy.
class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
    virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12();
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
    int unk18[6];
};

typedef void (*NativeFunction)(const GASFnCall&);
class GASCFunctionObject : public GASFunctionObject {
public:
    GASCFunctionObject(NativeFunction) throw();
    NativeFunction unk30;
};

namespace Stub { void NoOp(const GASFnCall&); }
class GASTextFieldCtorFunction : public GASCFunctionObject {
public:
    __forceinline GASTextFieldCtorFunction() throw() : GASCFunctionObject(Stub::NoOp) {}
    virtual ~GASTextFieldCtorFunction();
};

struct GASFunctionRef {
    GASFunctionObject* function;
    void FUN_00980BD0(GASFunctionObject*, unsigned char);
};

class GASTextFieldProto : public GASObject {
    int unk18[16];
public:
    GASTextFieldProto(GASStringContext*, GASObject*, GASFunctionRef*) throw();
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

// Operations absent from the published context and value headers.
struct ContextOperations {
    void FUN_00928B10(GASStringContext*, GASFunctionObject*);
    GPtr<GASObject>* FUN_00939640(GPtr<GASObject>*, unsigned) throw();
};
struct ValueOperations {
    GASValue* FUN_00982C80(GASFunctionRef*);
};

__forceinline GASObject* LookupPtr::fetch(GASGlobalContext* global, unsigned key) throw() {
    return reinterpret_cast<ContextOperations*>(global)->FUN_00939640(this, key)->p;
}

struct RegistrationLocals {
    GASStringContext strings;
    PrototypeEntry entry;
    GASValue value;
};

// Registers the TextField prototype and exposes its constructor on the global object.
// FUNCTION: 0x00929F30
GASFunctionRef* FUN_00929F30(GASFunctionRef* out, GASGlobalContext* volatile input) {
    GPtr<GASObject> held;
    RegistrationLocals locals;
    GASGlobalContext* global = input;
    locals.strings.global = global;
    locals.strings.version = 8;

    GASTextFieldCtorFunction* ctor = new GASTextFieldCtorFunction;
    out->FUN_00980BD0(ctor, 0);
    GASTextFieldProto* proto = new GASTextFieldProto(
        &locals.strings, LookupPtr().fetch(global, 1), out);

    if (proto)
        reinterpret_cast<RefCountOps*>(proto->unk8)->add(proto);
    held.p = proto;
    int key = 10;
    locals.entry.key = &key;
    locals.entry.object = &held.p;
    reinterpret_cast<PrototypeTable*>(&global->m270)->FUN_00928250(&locals.entry);
    held.release();

    unsigned char& flags = *(unsigned char*)&input;
    GASObject* receiver = reinterpret_cast<GASObject*>(global->o290);
    __assume(receiver);
    GASObjectInterface* object = receiver;
    typedef void (__thiscall *Method)(GASObjectInterface*, GASStringContext*, GASString*, GASValue*, unsigned char*);
    flags = 0;
    Method* slot = *(Method**)object + 12;
    (*slot)(object, &locals.strings, reinterpret_cast<GASString*>(reinterpret_cast<char*>(global) + 0x38),
                         reinterpret_cast<ValueOperations*>(&locals.value)->FUN_00982C80(out), &flags);
    GASFunctionObject* function;
    if (locals.value.type >= 5) {
        locals.value.FUN_00983360();
        function = out->function;
    } else {
        function = out->function;
    }
    reinterpret_cast<ContextOperations*>(global)->FUN_00928B10(&locals.strings, function);
    if (proto)
        reinterpret_cast<RefCountOps*>(proto->unk8)->release(proto, 0);
    return out;
}

