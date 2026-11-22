struct Node { int a,b; int key; };
struct ContextData { char pad[0x124]; Node* first; Node* second; };
struct Context { ContextData* data; unsigned char mode; };
struct State { int p[3]; };
struct GASValue { int p[3]; void FUN_00980E00(const GASValue*, unsigned char); void FUN_00980E50(const GASValue&); void FUN_00983ED0(const GASValue*); };
struct Value { unsigned char type; unsigned char flag; short pad; int data[3]; void FUN_00983360(); void FUN_00983480(const Value*); };
void __fastcall FUN_009808A0(Node*);
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct GASObject {
 char pad[4]; void* unk4; char pad8[0x24]; GASValue unk2C; GASValue unk38;
 bool vfunction14(Context*, Node**, GASValue*);
 bool vfunction8(Context*, Node**, Value*);
};
struct GASTextFieldObject {}; struct GASEnvironment {};
template<class T, class E> struct GASPrototype : GASObject { bool FUN_0096D130(Context*, Node**, GASValue*); };
struct Callback { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool f13(Context*, Node**, GASValue*); };
// Resolves the two prototype properties and falls back to the base object.
// FUNCTION: 0x0096D130
bool GASPrototype<GASTextFieldObject,GASEnvironment>::FUN_0096D130(Context* ctx, Node** name, GASValue* out) {
 Node** entry = &ctx->data->second;
 bool first;
 if (ctx->mode > 6) first = *entry == *name;
 else { if ((*name)->key == 0) FUN_009808A0(*name); first = (*entry)->key == (*name)->key; }
 if (!first) {
  entry = &ctx->data->first;
  bool second;
  if (ctx->mode > 6) second = *entry == *name;
  else { if ((*name)->key == 0) FUN_009808A0(*name); second = (*entry)->key == (*name)->key; }
  if (!second) return GASObject::vfunction14(ctx,name,out);
 }
 Value tmp; tmp.type=0; tmp.flag=0;
 Value result; result.type=10;
 if (GASObject::vfunction8(ctx,name,&tmp)) result.FUN_00983480(&tmp);
 if (result.type != 10) ((Value*)out)->FUN_00983480(&result);
 else {
  GASValue v; v.FUN_00980E00(&unk2C,0);
  if (first) v.FUN_00980E50(unk38);
  else { GASValue v2; v2.FUN_00980E00(&unk2C,0); v.FUN_00980E50(v2); FUN_00980BF0((State*)&v2); }
  if (!v.p[0]) {
   void* callback = unk4;
   if (callback) {
   bool b = ((Callback*)((char*)callback+0x10))->f13(ctx,name,out);
   FUN_00980BF0((State*)&v);
   if (result.type >= 5) result.FUN_00983360();
   if (tmp.type >= 5) tmp.FUN_00983360();
   return b;
   }
  }
  out->FUN_00983ED0(&v); FUN_00980BF0((State*)&v);
 }
 if (result.type >= 5) result.FUN_00983360();
 if (tmp.type >= 5) tmp.FUN_00983360();
 return true;
}



