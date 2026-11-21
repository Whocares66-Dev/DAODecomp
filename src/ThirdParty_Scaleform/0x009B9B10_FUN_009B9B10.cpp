class GASEnvironment;
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
struct GASValue;
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: GASObject(int) throw(); void vfunction16(GASEnvironment*, GASObject*); int pad18[6]; bool FUN_0096EE10(GASEnvironment*,GASValue*); };
int** __fastcall FUN_0090F280(int**);
class GASSoundObject : public GASObject { public: int* unk30; int unk34; virtual ~GASSoundObject() throw(); __forceinline GASSoundObject(GASEnvironment*& env, GASObject*& obj) throw() : GASObject(0) { FUN_0090F280(&unk30); unk34=0; ((GASObject*)((char*)this+0x10))->vfunction16(env,obj); } };
struct GASValue { unsigned char type; int pad[3]; GASValue* FUN_00982B90(GASObject*); void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct State { GASObject* object; int pad[2]; void FUN_00980BA0(void*,unsigned char); void FUN_00980C30(unsigned char); };
template<class T, class U> class GASPrototype : public T { public: State unk38; State unk44; int unk50; GASPrototype(GASEnvironment*, GASObject*, int*) throw(); virtual ~GASPrototype() throw(); };
typedef void (__thiscall *DispatchFn)(GASObjectInterface*,GASEnvironment*,void*,void*,void*);
// Initializes a sound prototype and installs its object value.
// FUNCTION: 0x009B9B10
template<> GASPrototype<GASSoundObject,GASEnvironment>::GASPrototype(GASEnvironment* context, GASObject* arg, int* value) throw() : GASSoundObject(context,arg) {
 unk38.FUN_00980BA0(0,2); unk38.FUN_00980C30(1);
 unk44.FUN_00980BA0(0,2); unk44.FUN_00980C30(1);
 unk50=0;
 GASValue temp; ((FUN_00982C80*)&temp)->Run(value); FUN_0096EE10(context,&temp); if(temp.type>=5) temp.FUN_00983360();
 GASEnvironment* c=context;
 char* object=(char*)unk38.object;
 GASObjectInterface* receiver=(GASObjectInterface*)(object+0x10);
 void* name=(char*)*(int*)c+0x11c;
 *(unsigned char*)&arg=3;
 DispatchFn& method=*(DispatchFn*)(*(char**)(object+0x10)+0x30);
 method((GASObjectInterface* volatile&)receiver,c,name,temp.FUN_00982B90(this),&arg);
 if(temp.type>=5) temp.FUN_00983360();
}
