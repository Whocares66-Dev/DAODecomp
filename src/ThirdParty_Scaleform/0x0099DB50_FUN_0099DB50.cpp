struct GASObject;
struct GASValue { unsigned char type; int pad[3]; void FUN_00983360() throw(); GASValue* FUN_00982B90(GASObject*) throw(); };
struct FUN_00982C80 { void* Run(int*) throw(); };
struct GASObjectInterface { virtual ~GASObjectInterface() throw() {} virtual void f1() throw(); virtual void f2() throw(); virtual void f3() throw(); virtual void f4() throw(); virtual void f5() throw(); virtual void f6() throw(); virtual void f7() throw(); virtual void f8() throw(); virtual void f9() throw(); virtual void f10() throw(); virtual void f11() throw(); virtual void invoke(int**, void*, GASValue*, void*) throw(); int pad4[7]; };
typedef void (__thiscall *Invoke)(GASObjectInterface*, int**, void*, GASValue*, void*);
struct Dispatch { void* pad[12]; Invoke invoke; };
struct State { GASObject* object; int unk4; int unk8; void FUN_00980BA0(void*, unsigned char) throw(); void FUN_00980C30(unsigned char) throw(); };
union Arg { GASValue* value; unsigned char type; };
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw() {} char pad[0xc]; };
struct GASObject : GRefCountBaseImpl, GASObjectInterface { GASObject(int**) throw(); void FUN_009CB2C0(int**, Arg) throw(); };
template<class T, class U> struct GASPrototype : T { State unk30; State unk3C; int unk48; GASPrototype(int**, int*) throw(); };
struct GASEnvironment;
// Initializes the prototype and binds its object value.
// FUNCTION: 0x0099DB50
template<> GASPrototype<GASObject,GASEnvironment>::GASPrototype(int** context, int* p) throw() : GASObject(context) {
 unk30.FUN_00980BA0(0, 2); unk30.FUN_00980C30(1);
 unk3C.FUN_00980BA0(0, 2); unk3C.FUN_00980C30(1);
 unk48=0;
 GASValue v;
 ((FUN_00982C80*)&v)->Run(p);
 Arg arg; arg.value=&v; FUN_009CB2C0(context, arg);
 if (v.type>=5) v.FUN_00983360();
 GASObject* object=unk30.object;
 __assume(object != 0);
 GASObjectInterface* iface=static_cast<GASObjectInterface*>(object);
 char* c=(char*)*context + 0x11c;
 unsigned char flags=3;
 p=(int*)iface;
 Invoke* invoke=&(*(Dispatch**)iface)->invoke;
 (*invoke)((GASObjectInterface*)p,context,c,v.FUN_00982B90(this),&flags);
 if (v.type>=5) v.FUN_00983360();
}


