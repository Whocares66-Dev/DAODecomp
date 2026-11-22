void __fastcall FUN_009808A0(int*);
struct State { void* unk0; void* unk4; unsigned char unk8; };
void __fastcall FUN_00980BF0(State*);
struct FUN_00980C80_owner { void* unk0; void* unk4; unsigned char unk8; void FUN_00980E50(const FUN_00980C80_owner&); };
struct GASValue : FUN_00980C80_owner { void FUN_00980E00(const GASValue*, unsigned char); void FUN_00983ED0(const GASValue*); };
struct Ref;
#pragma pack(push,4)
struct Value { unsigned char tag; union { unsigned char b; double d; int i; Ref* p; GASValue value; } data; void FUN_00983360(); };
#pragma pack(pop)
// The copy helper receives its source pointer on the stack; EDX is unused.
struct ValueArg { const Value* p; };
void __fastcall FUN_00983480(Value* self, ValueArg arg);
struct Ref { int pad[4]; struct { void* pad[13]; bool (__thiscall *unk34)(void*, int*, int*, unsigned char*); }* unk10; };
struct GASObject { int unk0; Ref* unk4; int pad8[7]; GASValue unk24; FUN_00980C80_owner unk30; bool vfunction8(int*,int*,int*); };
struct GASStringObject : GASObject { bool FUN_009B41E0(int*,int*,unsigned char*); };
template<class T, class U> struct GASPrototype : GASStringObject { bool FUN_009B5880(int*,int*,unsigned char*); };
struct GASEnvironment;
// Handles special string prototype properties and delegates other lookups.
// FUNCTION: 0x009B5880
bool GASPrototype<GASStringObject,GASEnvironment>::FUN_009B5880(int* a, int* b, unsigned char* out) {
 int* p = (int*)(*a + 0x128);
 bool eq;
 if (((unsigned char*)a)[4] > 6) eq = *p == *b;
 else {
  if (((int*)*b)[2] == 0) FUN_009808A0((int*)*b);
  eq = ((int*)*p)[2] == ((int*)*b)[2];
 }
 if (!eq) {
  p = (int*)(*a + 0x124);
  bool eq2;
  if (((unsigned char*)a)[4] > 6) eq2 = *p == *b;
  else {
   if (((int*)*b)[2] == 0) FUN_009808A0((int*)*b);
   eq2 = ((int*)*p)[2] == ((int*)*b)[2];
  }
  if (!eq2) return GASStringObject::FUN_009B41E0(a,b,out);
 }
 Value result;
 Value value;
 result.tag = 0; ((unsigned char*)&result)[1] = 0; value.tag = 10;
 if (GASObject::vfunction8(a,b,(int*)&result)) { ValueArg arg = { &result }; FUN_00983480(&value, arg); }
 if (value.tag != 10) { ValueArg arg = { &value }; FUN_00983480((Value*)out, arg); }
 else {
  GASValue v;
  v.FUN_00980E00(&unk24,0);
  if (eq) v.FUN_00980E50(unk30);
  else {
   GASValue v2;
   v2.FUN_00980E00(&unk24,0);
   v.FUN_00980E50(v2);
   FUN_00980BF0((State*)&v2);
  }
  Ref* ref;
  if (!v.unk0 && (ref = unk4)) {
   bool r = ref->unk10->unk34(&ref->unk10,a,b,out);
   FUN_00980BF0((State*)&v);
   if (value.tag >= 5) value.FUN_00983360();
   if (result.tag >= 5) result.FUN_00983360();
   return r;
  }
  ((GASValue*)out)->FUN_00983ED0(&v);
  FUN_00980BF0((State*)&v);
 }
 if (value.tag >= 5) value.FUN_00983360();
 if (result.tag >= 5) result.FUN_00983360();
 return true;
}
