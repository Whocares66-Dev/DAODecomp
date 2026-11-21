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
    GASObject::vfunction16(context, prototype);
}

