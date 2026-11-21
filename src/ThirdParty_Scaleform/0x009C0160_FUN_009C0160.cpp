struct GASStringContext;
struct GFxMovieRoot;
struct GASFnCall;
struct GASValue;
typedef void (*NativeFunction)(GASFnCall&);

void FUN_009BE430(GASFnCall&);
void FUN_009BF730(GASFnCall&);

struct GRefCountBaseImpl {
    virtual ~GRefCountBaseImpl() throw();
    unsigned unk4[3];
};

struct GASObjectInterface {
    virtual ~GASObjectInterface() throw();
    bool FUN_009202F0(GASStringContext*, const char*, const GASValue&, const unsigned char&) throw();
};

struct GASObject : GRefCountBaseImpl, GASObjectInterface {
    unsigned unk14[7];
};

struct GASFunctionObject : GASObject {};
struct GASCFunctionObject : GASFunctionObject {
    GASCFunctionObject(NativeFunction) throw();
    NativeFunction function;
};

struct GFxASMouseListener {
    virtual ~GFxASMouseListener() throw();
};

struct GFxMovieRoot {
    char pad0[0x9c4];
    GFxASMouseListener* listener;
};

template<class T>
struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned capacity;

    __forceinline GArrayDataBase() throw() : data(0), size(0), capacity(0) {}
};

struct FUN_00980C80_owner {
    GASCFunctionObject* unk0;
    void* unk4;
    unsigned char flags;

    void FUN_00980BA0(GASCFunctionObject*, unsigned char) throw();
    void FUN_00980E50(const FUN_00980C80_owner&) throw();
    void FUN_00980BF0() throw();

    __forceinline FUN_00980C80_owner(GASCFunctionObject* object, unsigned char flags) throw() {
        FUN_00980BA0(object, flags);
    }

    __forceinline ~FUN_00980C80_owner() throw() { FUN_00980BF0(); }
};

struct GASValue {
    unsigned char type;
    unsigned unk4[3];

    GASValue(NativeFunction) throw();
    FUN_00980C80_owner FUN_00983020(unsigned) throw();
    void FUN_00983360() throw();

    __forceinline ~GASValue() throw() {
        if (type >= 5)
            FUN_00983360();
    }
};

struct Entry {
    const char* name;
    NativeFunction function;
};

extern Entry DAT_00B52F9C[];

struct GASMouseCtorFunction : GASCFunctionObject, GFxASMouseListener {
    GArrayDataBase<void> unk38;
    GArrayDataBase<void> unk44;
    FUN_00980C80_owner unk50;

    GASMouseCtorFunction(GASStringContext*, GFxMovieRoot*) throw();
    virtual ~GASMouseCtorFunction() throw();
};

// Installs the mouse listener, registers the native methods, and stores the cursor callback.
// FUNCTION: 0x009C0160
GASMouseCtorFunction::GASMouseCtorFunction(GASStringContext* context, GFxMovieRoot* movie) throw()
    : GASCFunctionObject(FUN_009BE430), unk50(0, 0)
{
    movie->listener = this;
    for (int i = 0; DAT_00B52F9C[i].name; ++i) {
        const unsigned char flags = 7;
        FUN_009202F0(context, DAT_00B52F9C[i].name, GASValue(DAT_00B52F9C[i].function), flags);
    }
    unk50.FUN_00980E50(GASValue(FUN_009BF730).FUN_00983020(0));
}
