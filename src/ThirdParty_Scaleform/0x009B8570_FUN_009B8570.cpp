// The global-context header also owns a legacy refcount declaration.
#define GRefCountBaseImpl GASGlobalContextRefCountBaseImpl
#include "GASGlobalContext.h"
#undef GRefCountBaseImpl
#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"
class GASObject;
struct GASStringContext;

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    GASObject(GASObject*) throw();
    void vfunction16(GASStringContext*, GASObject*);
    virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
    int pad18[6];
};

int** __fastcall FUN_0090F280(int**);

struct GASGlobalContext;

template<class T>
class GPtr {
public:
    T* object;
    __forceinline GPtr(GASGlobalContext*, unsigned);
    __forceinline ~GPtr() throw() {
        if (object)
            ((GASObjectInterface::Data::VTable*)object->unk8)->release(
                (GASObjectInterface::Data*)object, 0);
    }
};

void __fastcall FUN_00939640(void*, void*, GPtr<GASObject>*, unsigned);

template<class T>
__forceinline GPtr<T>::GPtr(GASGlobalContext* g, unsigned type) {
    ((void (__thiscall *)(void*, GPtr<GASObject>*, unsigned))FUN_00939640)(g, (GPtr<GASObject>*)this, type);
}

struct GASStringContext {
    GASGlobalContext* global;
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

class GFxHolder {
public:
    char pad[0x78];
    GASStringContext context;
    void* Forward();
};

class GASArrayObject : public GASObject {
public:
    virtual ~GASArrayObject() throw();
    GASArrayObject(GFxHolder*) throw();
    void* unk30;
    GArrayDataBase<GASValue*> elements;
    int* unk40;
    int recursionDepth;
};

// Constructs an empty array and sets its prototype from the string context.
// FUNCTION: 0x009B8570
GASArrayObject::GASArrayObject(GFxHolder* holder) throw()
    : GASObject(0), unk30(holder->Forward()) {
    FUN_0090F280(&unk40);
    recursionDepth = 0;
    ((GASObject*)((char*)this + sizeof(GRefCountBaseImpl)))->GASObject::vfunction16(&holder->context, GPtr<GASObject>(holder->context.global, 2).object);
}

