struct GASObject;
class GRefCountBaseImpl { public: GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); int unk4, unk8, unkC; };
class GASObjectInterface { public: GASObjectInterface() throw(); virtual void v0(); int unk4; volatile int unk8; void FUN_00980BA0(void*, unsigned char) throw(); void FUN_00939640(GASObject**, int) throw(); };
struct GASObject;
struct GASRefVTable { void (__thiscall *AddRef)(GASObject*); void (__fastcall *Release)(GASObject*, int) throw(); };
struct GASEnvironment { char pad[0x78]; void* unk78; };
void __fastcall FUN_00939640(void*, void*, GASObject**, int);
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);
class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
    char unk1C[12]; void* unk28; char unk2C;
    GASObject(GASEnvironment*) throw();
    virtual ~GASObject() throw();
    void FUN_0099ADF0() throw();
    void FUN_00920440(GASEnvironment*, GASObject*) throw();
};
// Constructs an object and initializes its reference from the environment.
// FUNCTION: 0x0099CCA0
GASObject::GASObject(GASEnvironment* env) throw() {
    GASObjectInterface::unk8 = 0;
    ((GASObjectInterface*)unk1C)->FUN_00980BA0(0, 0);
    unk28 = 0;
    unk2C = 0;
    FUN_0099ADF0();
    GASEnvironment* p = (GASEnvironment*)&env->unk78;
    ((GASObjectInterface*)env->unk78)->FUN_00939640((GASObject**)&env, 1);
    ((GASObject*)((char*)this + 0x10))->FUN_00920440(p, (GASObject*)env);
    if (env) ((GASRefVTable*)((GRefCountBaseImpl*)env)->unk8)->Release((GASObject*)env, 0);
}






