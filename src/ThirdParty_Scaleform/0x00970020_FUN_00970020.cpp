class GASObject;
class GFxASCharacter;
struct GASStringContext;

struct GASRefVTable {
    void (__thiscall* AddRef)(GASObject*);
    void (__fastcall* Release)(GASObject*, int);
};

template<class T> class GRefCountBase {
public:
    virtual ~GRefCountBase() throw();
    int unk4;
    GASRefVTable* refs;
    int unkC;
};

class GASObjectInterface {
public:
    virtual ~GASObjectInterface() throw();
    int pad4[7];
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    GASObject(int) throw();
    void vfunction16(GASStringContext*, GASObject*);
};

struct GASGlobalContext {
    GASObject** FUN_00939640(GASObject**, unsigned);
};

struct GASStringContext { GASGlobalContext* global; };
struct GASEnvironment { int pad0[30]; GASStringContext context; };

template<class T> struct CharacterRef {
    int* count;
    T* character;
    __forceinline CharacterRef() { count=0; character=0; }
};
class GASButtonObject : public GASObject {
public:
    CharacterRef<GFxASCharacter> unk30;
    GASButtonObject(GASEnvironment*) throw();
};

// Initializes an unbound button and installs the global button prototype.
// FUNCTION: 0x00970020
GASButtonObject::GASButtonObject(GASEnvironment* env) throw() : GASObject(0) {
    GASStringContext* context = &env->context;
    context->global->FUN_00939640((GASObject**)&env, 9);
    reinterpret_cast<GASObject*>(static_cast<GASObjectInterface*>(this))->GASObject::vfunction16(context, (GASObject*)env);
    GASObject* prototype = (GASObject*)env;
    if (prototype) prototype->refs->Release(prototype, 0);
}
