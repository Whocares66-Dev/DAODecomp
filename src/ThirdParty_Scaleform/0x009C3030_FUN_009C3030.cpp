template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: int pad2[7]; GASObject(int) throw(); void vfunction16(void*,void*); };
class GASDate : public GASObject { public: int pad3[12]; GASDate(int** c,int& a) throw() : GASObject(0) { ((GASObject*)((char*)this+0x10))->GASObject::vfunction16(c,(void*)a); } };
struct GASValue { unsigned char type; int pad[3]; GASValue* FUN_00982B90(GASObject*); void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct State { void* object; int pad[2]; void FUN_00980BA0(void*,unsigned char); void FUN_00980C30(unsigned char); };
union Arg { GASValue* value; unsigned char type; };
template<class T, class U> class GASPrototype : public T { public: State unk60; State unk6C; int unk78; GASPrototype(int**, int, int*) throw(); virtual ~GASPrototype() throw(); };
typedef void (__thiscall *DispatchFn)(GASObjectInterface*,int**,void*,void*,void*);
class GASEnvironment;
bool __fastcall FUN_009C2C20(char*,void*,int**,Arg);
// Initializes the date prototype and installs its object value.
// FUNCTION: 0x009C3030
template<> GASPrototype<GASDate,GASEnvironment>::GASPrototype(int** context, int arg, int* value) throw() : GASDate(context,arg) {
 unk60.FUN_00980BA0(0,2); unk60.FUN_00980C30(1);
 unk6C.FUN_00980BA0(0,2); unk6C.FUN_00980C30(1);
 unk78=0;
 GASValue temp; ((FUN_00982C80*)&temp)->Run(value); Arg a; a.value=&temp; FUN_009C2C20((char*)this,&temp,context,a); if(temp.type>=5) temp.FUN_00983360();
 int** c=context;
 char* object=(char*)unk60.object;
 GASObjectInterface* iface=(GASObjectInterface*)((char*)object+0x10);
 void* name=(char*)*c+0x11c;
 *(unsigned char*)&arg=3;
 DispatchFn& method=*(DispatchFn*)(*(char**)((char*)object+0x10)+0x30);
 method((GASObjectInterface* volatile&)iface,c,name,temp.FUN_00982B90(this),&arg);
 if(temp.type>=5) temp.FUN_00983360();
}


