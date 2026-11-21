class GASEnvironment;
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void vfunction12(int**,void*,void*,void*); int pad[7]; };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: GASObject(int) throw(); void vfunction16(int**, int); };
class GASSelection : public GASObject { public: __forceinline GASSelection(int** a, const int& b) throw() : GASObject(0) { ((GASObject*)((char*)this+0x10))->vfunction16(a,b); } virtual ~GASSelection() throw(); };
struct GASValue { unsigned char type; int pad[3]; GASValue* FUN_00982B90(GASObject*); void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct State { GASObject* object; int pad[2]; void FUN_00980BA0(void*,unsigned char); void FUN_00980C30(unsigned char); };
template<class T, class U> class GASPrototype : public T { public: State unk30; State unk3C; int unk48; GASPrototype(int**,int,int*) throw(); virtual ~GASPrototype() throw(); void FUN_009CB2C0(int**,GASValue*); };
typedef void (__thiscall *DispatchFn)(GASObjectInterface*,int**,void*,void*,void*);
// Initializes a selection prototype and installs its object value.
// FUNCTION: 0x009BF190
template<> GASPrototype<GASSelection,GASEnvironment>::GASPrototype(int** context,int arg,int* value) throw() : GASSelection(context,arg) {
 unk30.FUN_00980BA0(0,2); unk30.FUN_00980C30(1);
 unk3C.FUN_00980BA0(0,2); unk3C.FUN_00980C30(1);
 unk48=0;
 GASValue temp; ((FUN_00982C80*)&temp)->Run(value); FUN_009CB2C0(context,&temp); if(temp.type>=5) temp.FUN_00983360();
 int** c=context; char* object=(char*)unk30.object; GASObjectInterface* iface=(GASObjectInterface*)(object+0x10); void* name=(char*)*c+0x11c; *(unsigned char*)&arg=3; DispatchFn& method=*(DispatchFn*)(*(char**)(object+0x10)+0x30);
 method((GASObjectInterface* volatile&)iface,c,name,temp.FUN_00982B90(this),&arg);
 if(temp.type>=5) temp.FUN_00983360();
}


