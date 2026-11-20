class GASObject;
struct GASStringContext;

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk4;
    struct RefCountOps {
        void (__thiscall *addRef)(GRefCountBaseImpl*);
        void (__fastcall *release)(GRefCountBaseImpl*, int);
    }* unk8;
    int unkC;
};

template<class T>
class GRefCountBase : public GRefCountBaseImpl {};

class GASObjectInterface {
public:
    virtual ~GASObjectInterface() throw();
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
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vfunction16(GASStringContext*, GASObject*);
    GASObject* unk4;
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    GASObject(GASObject*) throw();
    virtual void vfunction16(GASStringContext*, GASObject*);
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
            object->unk8->release(object, 0);
    }
};

struct GASGlobalContext {
    void FUN_00939640(GPtr<GASObject>*, unsigned type);
};

template<class T>
__forceinline GPtr<T>::GPtr(GASGlobalContext* g, unsigned type) {
    g->FUN_00939640((GPtr<GASObject>*)this, type);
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
    GASObject::vfunction16(&holder->context, GPtr<GASObject>(holder->context.global, 2).object);
}

