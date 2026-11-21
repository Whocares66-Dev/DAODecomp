class GASEnvironment {
public:
    struct Data { char pad0[0x11C]; };
    Data* data;
};

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int pad4[3];
};

class GASObjectInterface {
public:
    virtual ~GASObjectInterface() throw();
    GASObjectInterface* unk4;
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
    GASObject(int) throw();
    void vfunction16(GASEnvironment*, GASObject*);
    int pad18[6];
};

struct TransformFields {
    int unk30;
    int unk34;
    int unk38;
    GASObject* unk3C;
    GASObject* volatile unk40;
    GASObject* volatile unk44;
    __forceinline TransformFields(GASObjectInterface* receiver, GASEnvironment* env, GASObject*& prototype)
        : unk30(0), unk34(0), unk38(0), unk3C(0), unk40(0), unk44(0) {
        reinterpret_cast<GASObject*>(receiver)->vfunction16(env, prototype);
    }
};

class GASTransformObject : public GASObject {
public:
    
    TransformFields fields;

    __forceinline GASTransformObject(GASEnvironment* env, GASObject*& prototype) throw()
        : GASObject(0), fields(this, env, prototype) {}
};

struct GASValue {
    unsigned char type;
    int payload[3];

    GASValue* FUN_00982C80(int*);
    GASValue* FUN_00982B90(GASObject*);
    void FUN_00983360();
};

struct State {
    GASObject* object;
    GASObject* unk4;
    unsigned char unk8;

    void FUN_00980BA0(GASObject*, unsigned char);
    void FUN_00980C30(unsigned char);
};

template<class T, class Env> class GASPrototype : public T {
public:
    State unk48, unk54;
    void* unk60;

    GASPrototype(Env*, GASObject*, int*) throw();
    virtual ~GASPrototype() throw();
    bool FUN_009C3800(Env*, GASValue*);
};

typedef void (__thiscall *DispatchFn)(GASObjectInterface*, GASEnvironment*, void*, GASValue*, unsigned char*);

// Initializes the transform prototype and installs its object value as an environment property.
// FUNCTION: 0x009C4430
template<> GASPrototype<GASTransformObject, GASEnvironment>::GASPrototype(
    GASEnvironment* env, GASObject* prototype, int* value) throw()
    : GASTransformObject(env, prototype) {
    unk48.FUN_00980BA0(0, 2);
    unk48.FUN_00980C30(1);
    unk54.FUN_00980BA0(0, 2);
    unk54.FUN_00980C30(1);
    unk60 = 0;

    GASValue temp;
    temp.FUN_00982C80(value);
    FUN_009C3800(env, &temp);
    if (temp.type >= 5)
        temp.FUN_00983360();

    char* object = reinterpret_cast<char*>(unk48.object);
    GASObjectInterface* receiver = reinterpret_cast<GASObjectInterface*>(object + 0x10);
    void* name = env->data + 1;
    unsigned char& flags = reinterpret_cast<unsigned char&>(prototype);
    flags = 3;
    DispatchFn& assign = (*reinterpret_cast<DispatchFn**>(object + 0x10))[12];
    assign((GASObjectInterface* volatile&)receiver, env, name, temp.FUN_00982B90(this), &flags);
    if (temp.type >= 5)
        temp.FUN_00983360();
}

