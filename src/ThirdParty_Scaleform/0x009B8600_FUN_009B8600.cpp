// This header carries its own declaration of GRefCountBaseImpl.
namespace GlobalContextTypes {
#include "GASGlobalContext.h"
}
using GlobalContextTypes::GASGlobalContext;
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
class GASObject;
struct GASStringContext;

class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
    GASObject(GASObject*) throw();
    void FUN_00920440(GASStringContext*, GASObject*);
    virtual void vf3();
    virtual void vf6();
    virtual void vf7();
    virtual void vf9();
    virtual void vf12();
    virtual void vf15();
    int pad18[6];
};

int** __fastcall FUN_0090F280(int**);

struct RefCountOps {
    void (__thiscall *addRef)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

template<class T> class GPtr;
GPtr<GASObject>* __fastcall FUN_00939640(GASGlobalContext*, void*, GPtr<GASObject>*, unsigned);

template<class T>
class GPtr {
public:
    T* object;
    __forceinline ~GPtr() throw() {
        if (object)
            reinterpret_cast<RefCountOps*>(object->unk8)->release(object, 0);
    }
};

struct GASStringContext {
    struct Global : GASGlobalContext {
        GPtr<GASObject> FUN_00939640(unsigned type);
    } *global;
};

struct GASValue;
template<class T>
class GArrayDataBase {
public:
    T* data;
    unsigned size;
    unsigned capacity;

    __forceinline GArrayDataBase() throw() : data(0), size(0), capacity(0) {}
};

class GASArrayObject : public GASObject {
public:
    virtual ~GASArrayObject() throw();
    GASArrayObject(GASStringContext*) throw();
    virtual void vf4();
    virtual void vf5();
    virtual void vf8();
    virtual void vf10();
    virtual void vf11();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    void* unk30;
    GArrayDataBase<GASValue*> elements;
    int* unk40;
    int recursionDepth;
};

// Constructs an empty array and sets its prototype from the string context.
// FUNCTION: 0x009B8600
GASArrayObject::GASArrayObject(GASStringContext* context) throw()
    : GASObject(0), unk30(0) {
    FUN_0090F280(&unk40);
    recursionDepth = 0;

    GASObjectInterface* iface = this;
    reinterpret_cast<GASObject*>(iface)->FUN_00920440(
        context, context->global->FUN_00939640(2).object);
}

