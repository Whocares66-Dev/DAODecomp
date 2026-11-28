#include "GRefCountBaseImpl.h"
#include "GASObjectInterface.h"

struct GASStringNode
{
    const char *text;
    void *owner;
    GASStringNode *next;
    int refs;
    void FUN_009802B0();
};

struct GASStringManager
{
    GASStringNode *FUN_00980310(const char *text, int length, unsigned flags) throw();
};

struct GASGlobalContext
{
    char pad0[0x23c];
    GASStringManager strings;
    void FUN_00939640(GASObjectInterface::Data **out, unsigned prototype);
};

struct GASStringContext
{
    GASGlobalContext *global;
};

struct GASString
{
    GASStringNode *node;

    __forceinline explicit GASString(GASStringNode *n) : node(n)
    {
        ++node->refs;
    }
    __forceinline GASString(const GASString &other) : node(other.node)
    {
        ++node->refs;
    }
    __forceinline ~GASString() throw()
    {
        GASStringNode *n = node;
        --n->refs;
        if (n->refs == 0)
            n->FUN_009802B0();
    }
};

struct ScopedValue : GASValue
{
    __forceinline ScopedValue()
    {
        type = 0;
    }
    __forceinline explicit ScopedValue(const GASString &string)
    {
        type = 5;
        data0 = reinterpret_cast<int>(string.node);
        ++string.node->refs;
    }
    __forceinline ~ScopedValue() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
    GASObject(int) throw();
    void vfunction16(GASStringContext *, GASObjectInterface::Data *);
    void vfunction13(GASStringContext *, const GASString &, const GASValue &, unsigned char *) throw();
    int pad18[6];
};

void FUN_009A4920(GASStringContext *, GASObjectInterface *);
bool FUN_009A42A0(GASEnvironment *, GASObjectInterface *, GASObjectInterface *);

class GASLoadVarsObject : public GASObject
{
  public:
    virtual ~GASLoadVarsObject() throw();
    double bytesLoaded, bytesTotal;
    GASLoadVarsObject(GASEnvironment *) throw();
};

// Initializes the LoadVars prototype, transfer counts, contentType and loaded
// properties.
// FUNCTION: 0x009BCD60
GASLoadVarsObject::GASLoadVarsObject(GASEnvironment *environment) throw() : GASObject(0)
{
    GASStringContext *context = reinterpret_cast<GASStringContext *>(reinterpret_cast<char *>(environment) + 0x78);
    GASEnvironment *original = environment;
    GASObjectInterface::Data *&prototype = reinterpret_cast<GASObjectInterface::Data *&>(environment);
    context->global->FUN_00939640(&prototype, 31);
    GASObjectInterface *iface = this;
    static_cast<GASObject *>(static_cast<void *>(iface))->vfunction16(context, prototype);
    if (prototype)
        prototype->unk8->release(prototype, 0);

    FUN_009A4920(context, iface);
    bytesLoaded = -1.0;
    bytesTotal = -1.0;
    FUN_009A42A0(original, iface, iface);

    GASGlobalContext *global = context->global;
    unsigned char &flags = reinterpret_cast<unsigned char &>(environment);
    flags = 1;
    {
        GASString mime(global->strings.FUN_00980310("application/x-www-form-urlencoded", 33, 0));
        ScopedValue value(mime);
        global = context->global;
        GASString key(global->strings.FUN_00980310("contentType", 11, 0));
        reinterpret_cast<GASObject *>(iface)->vfunction13(context, key, value, &flags);
    }
    global = context->global;
    flags = 1;
    {
        ScopedValue value;
        GASString key(global->strings.FUN_00980310("loaded", 6, 0));
        reinterpret_cast<GASObject *>(iface)->vfunction13(context, key, value, &flags);
    }
}
