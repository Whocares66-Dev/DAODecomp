class GASEnvironment;
class GASStringContext;
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: GASObject(int) throw(); int pad18[6]; };
void __fastcall FUN_00965B00(void*);
struct ClipState { int unk0, unk4; __forceinline ClipState() : unk0(0), unk4(0) {} };
class GASMovieClipObject : public GASObject { public:
 virtual ~GASMovieClipObject() throw();
 ClipState state; int unk38;
 void FUN_0096A1D0(GASStringContext*, GASObject*); void FUN_0096A440(int**, struct GASValue*);
 __forceinline GASMovieClipObject(int** context, int& arg) throw() : GASObject(0) { ((GASMovieClipObject*)((char*)this+0x10))->FUN_0096A1D0((GASStringContext*)context,(GASObject*)arg); FUN_00965B00(this); }
};
struct GASValue { unsigned char type; int pad[3]; GASValue* FUN_00982B90(GASObject*); void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct State { GASObject* object; int pad[2]; void FUN_00980BA0(void*,unsigned char); void FUN_00980C30(unsigned char); };
template<class T, class U> class GASPrototype : public T { public: State unk3c; State unk48; int unk54; GASPrototype(GASEnvironment&, int, int*) throw(); virtual ~GASPrototype() throw(); };

typedef void (__thiscall *DispatchFn)(GASObjectInterface*,int**,void*,void*,void*);
// Initializes the movie clip prototype and installs its object value.
// FUNCTION: 0x0096D020
template<> GASPrototype<GASMovieClipObject,GASEnvironment>::GASPrototype(GASEnvironment& env, int arg, int* value) throw() : GASMovieClipObject((int**)&env,arg) {
 int** context=(int**)&env;
 unk3c.FUN_00980BA0(0,2); unk3c.FUN_00980C30(1);
 unk48.FUN_00980BA0(0,2); unk48.FUN_00980C30(1);
 unk54=0;
 GASValue temp; ((FUN_00982C80*)&temp)->Run(value); FUN_0096A440(context,&temp); if(temp.type>=5) temp.FUN_00983360();
 int** c=context; char* object=(char*)unk3c.object; context=(int**)(object+0x10); void* name=(char*)*c+0x11c; *(unsigned char*)&arg=3; DispatchFn& dispatch = *(DispatchFn*)(*(char**)(object+0x10)+0x30);
 
 dispatch((GASObjectInterface* volatile&)context,c,name,temp.FUN_00982B90(this),&arg);
 if(temp.type>=5) temp.FUN_00983360();
}


