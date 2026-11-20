__forceinline void* operator new(unsigned int, void* p) { return p; }
class Ctx;
class GASObjectInterface {
public:
    virtual ~GASObjectInterface() throw();
    virtual void vf00();
    bool FUN_009202F0(Ctx*, const char*, void*, void*) throw();
};
class GASObject {
public:
    virtual ~GASObject() throw();
    virtual void vf00();
    int pad0[3];
};
class GASFunctionObject : public GASObject, public GASObjectInterface {
public:
    GASFunctionObject(int);
    virtual ~GASFunctionObject() throw();
    int pad10[7];
};
class GASCFunctionObject : public GASFunctionObject {
public:
    GASCFunctionObject(int*) throw();
    int* field_30;
    virtual ~GASCFunctionObject() throw();
    virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void* GetCurrentScene(); virtual void vf00();
};
class GASAsBroadcasterCtorFunction : public GASCFunctionObject {
public:
    GASAsBroadcasterCtorFunction(Ctx*);
    virtual ~GASAsBroadcasterCtorFunction() throw();
};
class GASValue {
public:
    unsigned int type;
    int data0, data1, data2;
    GASValue(int*) throw();
    void FUN_00983360() throw();
};
struct Entry { const char* name; int* function; };
extern Entry DAT_00B4FF74[];
extern int FUN_009A46A0;
// Registers the broadcaster's built-in functions.
// FUNCTION: 0x009A4840
GASAsBroadcasterCtorFunction::GASAsBroadcasterCtorFunction(Ctx* ctx) : GASCFunctionObject(&FUN_009A46A0)
{

    int i = 0;
    if (DAT_00B4FF74[i].name) {
    Ctx* original = ctx;
    do {
        int storage[4];
        GASValue* value = (GASValue*)storage;
        FUN_009202F0(original, DAT_00B4FF74[i].name, new (value) GASValue(DAT_00B4FF74[i].function), ((*(unsigned char*)&ctx = 7), &ctx));
        if ((unsigned char)value->type >= 5) value->FUN_00983360();
        ++i;
    } while (DAT_00B4FF74[i].name);
    }
}





