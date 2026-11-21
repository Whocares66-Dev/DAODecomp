template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: int pad2[7]; GASObject(int) throw(); void vfunction16(void*,void*); };
struct GASValue;
struct StyleSheetField { int value; StyleSheetField(int** c, int a, GASObject* p) : value(0) { p->GASObject::vfunction16(c,(void*)a); } };
class GASStyleSheetObject : public GASObject { public: StyleSheetField unk30; bool FUN_009AC540(int**,GASValue*); GASStyleSheetObject(int** c,int& a) throw() : GASObject(0), unk30(c,a,(GASObject*)((char*)this+0x10)) {} };
struct GASValue { unsigned char type; int pad[3]; GASValue* FUN_00982B90(GASObject*); void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct State { void* object; int pad[2]; void FUN_00980BA0(void*,unsigned char); void FUN_00980C30(unsigned char); };
class GASEnvironment;
template<class T, class U> class GASPrototype : public T { public: State unk34; State unk40; int unk4C; GASPrototype(int**, int, int*) throw(); virtual ~GASPrototype() throw(); };
bool __fastcall FUN_009AC540(char*,void*,int**,GASValue*);
typedef void (__thiscall *DispatchFn)(GASObjectInterface*,int**,void*,void*,void*);
// Initializes the style sheet prototype and installs its object value.
// FUNCTION: 0x009AE260
template<> GASPrototype<GASStyleSheetObject,GASEnvironment>::GASPrototype(int** context, int arg, int* value) throw() : GASStyleSheetObject(context,arg) {
 unk34.FUN_00980BA0(0,2); unk34.FUN_00980C30(1);
 unk40.FUN_00980BA0(0,2); unk40.FUN_00980C30(1);
 unk4C=0;
 GASValue temp; ((FUN_00982C80*)&temp)->Run(value); FUN_009AC540(context,&temp); if(temp.type>=5) temp.FUN_00983360();
 int** c=context;
 char* object=(char*)unk34.object;
 GASObjectInterface* iface=(GASObjectInterface*)(object+0x10);
 void* name=(char*)*c+0x11c;
 *(unsigned char*)&arg=3;
 DispatchFn& method=*(DispatchFn*)(*(char**)(object+0x10)+0x30);
 method((GASObjectInterface* volatile&)iface,c,name,temp.FUN_00982B90(this),&arg);
 if(temp.type>=5) temp.FUN_00983360();
}



