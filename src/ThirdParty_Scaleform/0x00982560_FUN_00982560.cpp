typedef unsigned int size_t_;
inline void* operator new(size_t_, void* p, int) throw() { return p; }
class GASCFunctionObject;
typedef void (__fastcall *HookFn)(GASCFunctionObject*, int);
template<class T> class GRefCountBase { public: virtual ~GRefCountBase(); int f4; HookFn* f8; int padc; };
class GASObjectInterface { public: virtual ~GASObjectInterface(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASFunctionObject : public GASObject { public: GASFunctionObject(int); virtual ~GASFunctionObject(); };
class GASCFunctionObject : public GASFunctionObject {
public:
    int pad[7];
    GASCFunctionObject(int);
    virtual ~GASCFunctionObject();
    int unk30;
};
struct GMemory { static void* __stdcall Alloc(unsigned int size); };
struct Owner { void FUN_00984200(GASCFunctionObject*); };
struct Ctx { int a; Owner* owner; int pad[4]; int arg; };

// Creates a GASCFunctionObject, hands it to the owner at +4, then calls its hook.
// FUNCTION: 0x00982560
void FUN_00982560(Ctx* ctx)
{
    GASCFunctionObject* m = (GASCFunctionObject*)GMemory::Alloc(0x34);
    GASCFunctionObject* p;
    if (m) {
        m->f4 = 0x56471e89;
        m->f8 = (HookFn*)0x9fe1234a;
        p = new (m, 0) GASCFunctionObject(ctx->arg);
    } else {
        p = 0;
    }
    ctx->owner->FUN_00984200(p);
    if (p) p->f8[1](p, 0);
}
