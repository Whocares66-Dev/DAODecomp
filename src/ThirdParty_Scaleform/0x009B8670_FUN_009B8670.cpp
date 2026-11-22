#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
class GASObject;
struct GASStringContext;



template<class T>
class GRefCountBase : public GRefCountBaseImpl {};


class GASObjectPrototypeInterface : public GASObjectInterface {
public:
    void FUN_00920440(GASStringContext*, GASObject*);
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectPrototypeInterface {
public:
    GASObject(GASObject*) throw();
    virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();

    int pad18[6];
};

int** __fastcall FUN_0090F280(int**);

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
    GASArrayObject(GASStringContext*, GASObject*) throw();
    void* unk30;
    GArrayDataBase<GASValue*> elements;
    int* unk40;
    int recursionDepth;
};

// Constructs an empty array and sets its prototype from the string context.
// FUNCTION: 0x009B8670
GASArrayObject::GASArrayObject(GASStringContext* context, GASObject* prototype) throw()
    : GASObject(0), unk30(0) {
    FUN_0090F280(&unk40);
    recursionDepth = 0;
    GASObject::FUN_00920440(context, prototype);
}

