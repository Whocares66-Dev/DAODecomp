class GASEnvironment;
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
struct GASValue;
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: GASObject(int) throw(); void FUN_00920440(GASEnvironment*, GASObject*); int pad18[6]; };
namespace GRenderer { class Cxform { public: Cxform() throw(); int pad[8]; }; }
class GASColorTransformObject : public GASObject { public: virtual ~GASColorTransformObject() throw(); GRenderer::Cxform cxform; __forceinline GASColorTransformObject(GASEnvironment*& env, GASObject*& obj) throw() : GASObject(0) { ((GASObject*)((char*)this+0x10))->FUN_00920440(env,obj); } };
struct GASValue { unsigned char type; int pad[3]; GASValue* FUN_00982B90(GASObject*); }; struct Value { void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct State { GASObject* object; int pad[2]; void FUN_00980BA0(void*,unsigned char); void FUN_00980C30(unsigned char); };
union Arg { GASValue* value; unsigned char type; };

template<class T, class U> class GASPrototype : public T { public: State unk50; State unk5c; int unk68; bool FUN_009C82E0(GASEnvironment*, Arg); GASPrototype(GASEnvironment*, GASObject*, int*) throw(); virtual ~GASPrototype() throw(); };
typedef void (__thiscall *DispatchFn)(GASObjectInterface*,GASEnvironment*,void*,void*,void*);
// Initializes the color transform prototype and installs its object value.
// FUNCTION: 0x009C8A60
template<> GASPrototype<GASColorTransformObject,GASEnvironment>::GASPrototype(GASEnvironment* context, GASObject* arg, int* value) throw() : GASColorTransformObject(context,arg) {
 unk50.FUN_00980BA0(0,2); unk50.FUN_00980C30(1);
 unk5c.FUN_00980BA0(0,2); unk5c.FUN_00980C30(1);
 unk68=0;
 GASValue temp; ((FUN_00982C80*)&temp)->Run(value); Arg a; a.value=&temp; FUN_009C82E0(context,a); if(temp.type>=5) ((Value*)&temp)->FUN_00983360();
 GASEnvironment* c=context;
 char* object=(char*)unk50.object;
 GASObjectInterface* receiver=(GASObjectInterface*)(object+0x10);
 void* name=(char*)*(int*)c+0x11c;
 *(unsigned char*)&arg=3;
 DispatchFn& method=*(DispatchFn*)(*(char**)(object+0x10)+0x30);
 method((GASObjectInterface* volatile&)receiver,c,name,temp.FUN_00982B90(this),&arg);
 if(temp.type>=5) ((Value*)&temp)->FUN_00983360();
}

