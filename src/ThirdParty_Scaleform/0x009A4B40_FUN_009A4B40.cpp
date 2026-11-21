class GASValue;
class GASEnvironment;
class GASObject;

template<class T>
class GRefCountBase {
public:
    virtual ~GRefCountBase() throw();
    int pad[3];
};

class GASObjectInterface {
public:
    virtual ~GASObjectInterface() throw();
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
    virtual void vf30(GASEnvironment*, void*, GASValue*, unsigned char*);
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    int pad[7];
    GASObject(int) throw();
    void vfunction16(GASEnvironment*, GASObject*);
};

struct Array {
    GASObject** items;
    unsigned size, capacity;
    __forceinline Array() : items(0), size(0), capacity(0) {}
};

class GASAsBroadcaster : public GASObject {
public:
    Array listeners;

    __forceinline void init(GASEnvironment* env, GASObject* obj) {
        reinterpret_cast<GASObject*>(static_cast<GASObjectInterface*>(this))
            ->GASObject::vfunction16(env, obj);
    }

    __forceinline GASAsBroadcaster(GASEnvironment*& env, GASObject*& obj) throw()
        : GASObject(0) {
        init(env, obj);
    }
};

class GASValue {
public:
    unsigned char type;
    unsigned char pad1;
    short pad2;
    int unk4, unk8, unkC;
    void* FUN_00982C80(int*);
    GASValue* FUN_00982B90(GASObject*);
    void FUN_00983360();
};

union Arg {
    GASValue* value;
    unsigned char type;
};

struct State {
    GASObject* object;
    int unk4, unk8;
    void FUN_00980BA0(void*, unsigned char);
    void FUN_00980C30(unsigned char);

    __forceinline State() throw() {
        FUN_00980BA0(0, 2);
        FUN_00980C30(1);
    }
};

struct GASEnvironmentData {
    int pad[0x11c / 4];
};

class GASEnvironment {
public:
    GASEnvironmentData* data;
};

template<class T, class U>
class GASPrototype : public T {
public:
    State unk3C, unk48;
    int unk54;

    GASPrototype(GASEnvironment*, GASObject*, int*) throw();
    bool FUN_009200A0(GASEnvironment*, Arg);
};

// Initializes the broadcaster prototype and registers it on the object in its first state.
// FUNCTION: 0x009A4B40
template<> GASPrototype<GASAsBroadcaster, GASEnvironment>::GASPrototype(
    GASEnvironment* env, GASObject* obj, int* source) throw()
    : GASAsBroadcaster(env, obj) {
    unk54 = 0;
    GASValue value;
    value.FUN_00982C80(source);
    Arg arg;
    arg.value = &value;
    FUN_009200A0(env, arg);
    if (value.type >= 5)
        value.FUN_00983360();

    GASObject* object = unk3C.object;
    __assume(object != 0);
    GASObjectInterface* receiver = static_cast<GASObjectInterface*>(object);
    void* name = reinterpret_cast<char*>(env->data) + 0x11c;
    *reinterpret_cast<unsigned char*>(&obj) = 3;

    typedef void (__thiscall *Operation)(GASObjectInterface*, GASEnvironment*,
                                         void*, GASValue*, unsigned char*);
    Operation& operation = (*reinterpret_cast<Operation**>(receiver))[12];
    operation((GASObjectInterface* volatile&)receiver, env, name,
              value.FUN_00982B90(this), reinterpret_cast<unsigned char*>(&obj));
    if (value.type >= 5)
        value.FUN_00983360();
}
