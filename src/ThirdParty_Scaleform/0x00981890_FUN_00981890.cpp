struct GASValue { unsigned char type; int a, b, c; };
void __fastcall FUN_00983360(GASValue* v) throw();

struct RefTable { void* s0; void (__fastcall *release)(void* obj, int zero) throw(); };
struct RefObj { int a; int b; RefTable* tab; };

template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASEnv { public: int pad[0x48]; };
class GASObjectInterface {
public:
    virtual ~GASObjectInterface() throw();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void vfunction13(GASEnv* env, int* name, GASValue* out, unsigned char* flags) throw();
    RefObj* field4;
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int); };
class GASFunctionObject : public GASObject { public: GASFunctionObject(int) throw(); virtual ~GASFunctionObject() throw(); int pad[6]; };
class GASCFunctionObject : public GASFunctionObject {
public:
    GASCFunctionObject(GASEnv* env, int unused, int* fn) throw();
    virtual ~GASCFunctionObject() throw();
    int* unk30;
};

// GASCFunctionObject constructor (env, unused, native fn): sets the function pointer, runs a 4-arg virtual on the interface subobject (slot 0x30), then releases and clears the ref at +0x14.
// FUNCTION: 0x00981890
GASCFunctionObject::GASCFunctionObject(GASEnv* env, int unused, int* fn) throw() : GASFunctionObject(0) {
    unk30 = fn;
    GASObjectInterface* oi = this;
    if (oi->field4 == 0) {
        GASValue v;
        ((unsigned char*)&fn)[0] = 3;
        v.type = 10;
        oi->vfunction13(env, (int*)(*(int*)env + 0x120), &v, (unsigned char*)&fn);
        if (v.type >= 5)
            FUN_00983360(&v);
    }
    if (oi->field4)
        oi->field4->tab->release(oi->field4, 0);
    oi->field4 = 0;
}
