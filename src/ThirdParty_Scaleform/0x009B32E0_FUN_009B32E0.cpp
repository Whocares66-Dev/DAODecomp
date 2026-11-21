class GASEnvironment;
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
struct GASValue;
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: GASObject(int) throw(); void vfunction16(GASEnvironment*, GASObject*); int pad18[6]; };
int** __fastcall FUN_0090F280(int**);
class GASNumberObject : public GASObject { public: double unk30; int unk38[2]; static void* vftable; static void* vftable_at_10; virtual ~GASNumberObject() throw(); bool FUN_009BC470(GASEnvironment*, GASValue*); __forceinline GASNumberObject(GASEnvironment*& env, GASObject*& obj) throw() : GASObject(0) { unk30=0.0; *(void**)this=&vftable; *(void**)((char*)this+0x10)=&vftable_at_10; FUN_0090F280((int**)unk38); ((GASObject*)((char*)this+0x10))->vfunction16(env,obj); } };
struct GASValue { unsigned char type; int pad[3]; GASValue* FUN_00982B90(GASObject*); void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct State { GASObject* object; int pad[2]; void FUN_00980BA0(void*,unsigned char); void FUN_00980C30(unsigned char); };
template<class T, class U> class GASPrototype : public T { public: State unk40; State unk4c; int unk58; GASPrototype(GASEnvironment*, GASObject*, int*) throw(); virtual ~GASPrototype() throw(); };
typedef void (__thiscall *DispatchFn)(GASObjectInterface*,GASEnvironment*,void*,void*,void*);
// Initializes a number prototype and installs its object value.
// FUNCTION: 0x009B32E0
template<> GASPrototype<GASNumberObject,GASEnvironment>::GASPrototype(GASEnvironment* context, GASObject* arg, int* value) throw() : GASNumberObject(context,arg) {
 unk40.FUN_00980BA0(0,2); unk40.FUN_00980C30(1);
 unk4c.FUN_00980BA0(0,2); unk4c.FUN_00980C30(1);
 unk58=0;
 GASValue temp; ((FUN_00982C80*)&temp)->Run(value); FUN_009BC470(context,&temp); if(temp.type>=5) temp.FUN_00983360();
 GASEnvironment* c=context;
 char* object=(char*)unk40.object;
 GASObjectInterface* receiver=(GASObjectInterface*)(object+0x10);
 void* name=(char*)*(int*)c+0x11c;
 *(unsigned char*)&arg=3;
 DispatchFn& method=*(DispatchFn*)(*(char**)(object+0x10)+0x30);
 method((GASObjectInterface* volatile&)receiver,c,name,temp.FUN_00982B90(this),&arg);
 if(temp.type>=5) temp.FUN_00983360();
}
