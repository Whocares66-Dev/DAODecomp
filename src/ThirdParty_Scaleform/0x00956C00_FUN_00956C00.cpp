struct Log; struct GASObject;
struct GASValue { unsigned char type, pad1, pad2, pad3; int rest0,rest1,rest2; GASValue* FUN_00983020(void*, unsigned); void FUN_00983360(); GASObject* FUN_00983120(Log*); };
struct GASObjectInterface { virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual bool vf6(Log*,void*,GASValue*); };
struct GASObject { int pad0[4]; GASObjectInterface iface; };
struct State { int a,b,c; };
struct GASFnCall; struct Wrapper { int a,b,c; void FUN_00980CD0(GASFnCall*,int); };
struct Stack { GASValue* top; GASValue* bottom; void Pop2(); };
struct Object936F50 { void FUN_00936F50(const double*); };
struct GASFnCall { int data[9]; GASFnCall(int,GASValue*,unsigned,int,int) throw(); ~GASFnCall() throw(); };
struct Log { char pad0[8]; Stack stack; char pad10[12]; int unk1C; char pad20[0x58]; void* unk78; };
struct Movie { char pad0[0x24]; void* unk24; char pad28[0x8f8]; struct Entry { unsigned cursor; char rest[44]; } entries[3]; char pad9b0[0x1c]; char unk9CC; void FUN_00956C00(unsigned, unsigned); };
void __fastcall FUN_00980BF0(State*);

__forceinline GASFnCall* MakeCall(GASFnCall* p, int a, GASValue* v, unsigned f, int d, int e) { return &p->GASFnCall::GASFnCall(a,v,f,d,e); }
bool FUN_009BF6E0(Movie*, unsigned, unsigned);
// Updates the mouse cursor through the movie's script or platform fallback.
// FUNCTION: 0x00956C00
void Movie::FUN_00956C00(unsigned a, unsigned b) {
 typedef Log* (__thiscall *GetLog)(void*);
 Log* log = (*(GetLog**)unk24)[23](unk24);
 if (unk9CC && *(unsigned char*)((char*)log->unk78+0x294)==1) {
  GASValue v; v.type=0;
  void* p=log->unk78;
  void* obj=*(void**)((char*)p+0x290);
  typedef bool (__thiscall *Get)(void*,void*,void*,GASValue*);
  if ((*(Get**)((char*)obj+0x10))[13]((char*)obj+0x10,&log->unk78,(char*)p+0x7c,&v)) {
   GASObject* result=v.FUN_00983120(log);
   if(result) {
    GASValue v2; void* target=log->unk78;
    typedef bool (__thiscall *Get2)(void*,Log*,void*,GASValue*);
    if (result->iface.vf6(log,(char*)target+0x1f4,(v2.type=0,&v2))) {
     State state; v2.FUN_00983020(&state,(unsigned)log);
     if(state.a) {
      GASValue v3; v3.type=0;
      double d=(double)a; ((Object936F50*)log)->FUN_00936F50(&d);
      d=(double)b; ((Object936F50*)log)->FUN_00936F50(&d);
      { struct { int a,b,c,d,e,f,g,h,i; } storage; GASFnCall* call=(GASFnCall*)&storage; 
       ((Wrapper*)&state)->FUN_00980CD0(MakeCall(call,(int)&v3,&v,(unsigned)log,2,(log->stack.top-log->stack.bottom)+log->unk1C*32-32),0); call->GASFnCall::~GASFnCall(); }
      log->stack.Pop2();
      if(v3.type>=5) v3.FUN_00983360();
     }
     FUN_00980BF0(&state);
    }
    if(v2.type>=5) v2.FUN_00983360();
   }
  }
  if(v.type>=5) v.FUN_00983360();
 } else if(b!=entries[a].cursor) FUN_009BF6E0(this,a,b);
 entries[a].cursor=b;
}









