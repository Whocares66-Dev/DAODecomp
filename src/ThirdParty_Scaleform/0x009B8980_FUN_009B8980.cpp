template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void vfunction12(int**, void*, void*, void*); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: int pad2[7]; };
class GASArrayObject : public GASObject { public: int pad30[6]; GASArrayObject(int**, int) throw(); };
struct GASValue { unsigned char type; int pad[3]; GASValue* FUN_00982B90(GASObject*); void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct State { void* object; int pad[2]; void FUN_00980BA0(void*,unsigned char); void FUN_00980C30(unsigned char); };
union Arg { GASValue* value; unsigned char type; };
template<class T, class U> class GASPrototype : public T { public: State unk48; State unk54; int unk60; GASPrototype(int**, int, int*) throw(); virtual ~GASPrototype() throw(); bool FUN_009C3800(int**, Arg); };
typedef void (__thiscall *DispatchFn)(GASObjectInterface*,int**,void*,void*,void*);
class GASEnvironment;
// Initializes the array prototype and installs its object value.
// FUNCTION: 0x009B8980
template<> GASPrototype<GASArrayObject,GASEnvironment>::GASPrototype(int** context, int arg, int* value) throw() : GASArrayObject(context,arg) {
 unk48.FUN_00980BA0(0,2); unk48.FUN_00980C30(1);
 unk54.FUN_00980BA0(0,2); unk54.FUN_00980C30(1);
 unk60=0;
 GASValue temp; ((FUN_00982C80*)&temp)->Run(value); Arg a; a.value=&temp; FUN_009C3800(context,a); if(temp.type>=5) temp.FUN_00983360();
 int** c=context;
 char* object=(char*)unk48.object;
 context=(int**)((char*)object+0x10);
 void* name=(char*)*c+0x11c;
 *(unsigned char*)&arg=3;
 DispatchFn& method=*(DispatchFn*)(*(char**)((char*)object+0x10)+0x30);
 method((GASObjectInterface* volatile&)context,c,name,temp.FUN_00982B90(this),&arg);
 if(temp.type>=5) temp.FUN_00983360();
}
