struct Value { unsigned char type; unsigned char flag; short pad; int data[3]; void FUN_00983360(); void FUN_00983480(const Value*); };
void __fastcall FUN_00983480(Value*, void*, const Value*);
void __fastcall FUN_009808A0(int*);
struct GASValue { int data[3]; void FUN_00980E00(const GASValue*, unsigned char); void FUN_00980E50(const GASValue&); void FUN_00983ED0(const GASValue*); };
void __fastcall FUN_00980BF0(GASValue*);
struct GASStringNode { int a,b; int hash; };
struct GASString { GASStringNode* node; };
struct GASEnvironment { char pad[0x124]; GASString a,b; };
struct Context { GASEnvironment* env; unsigned char version; };
struct GASObject;
struct GASObjectInterface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool f13(Context*, GASString*, GASValue*); };
struct GASObjectParent { char pad[0x10]; GASObjectInterface iface; };
struct GASObject { char pad0[4]; GASObjectParent* parent; char pad8[0x1c]; GASValue value; GASValue other; bool vfunction14(Context*, GASString*, GASValue*); bool vfunction8(Context*, GASString*, Value*); };
template<class T, class U> struct GASPrototype : GASObject { bool FUN_009B9590(Context*, GASString*, GASValue*); };
struct GASBitmapData;
// Resolves two special properties before falling back to the object implementation.
// FUNCTION: 0x009B9590
bool GASPrototype<GASBitmapData,GASEnvironment>::FUN_009B9590(Context* ctx, GASString* name, GASValue* out) {
 GASString* p = &ctx->env->b;
 bool first;
 if (ctx->version > 6) first = p->node == name->node;
 else { if (!name->node->hash) FUN_009808A0((int*)name->node); first = p->node->hash == name->node->hash; }
 if (!first) {
  p = &ctx->env->a;
  bool second;
  if (ctx->version > 6) second = p->node == name->node;
  else { if (!name->node->hash) FUN_009808A0((int*)name->node); second = p->node->hash == name->node->hash; }
  if (!second) return GASObject::vfunction14(ctx,name,out);
 }
 Value tmp; tmp.type=0; tmp.flag=0;
 Value result; result.type=10;
 if (GASObject::vfunction8(ctx,name,&tmp)) result.FUN_00983480(&tmp);
 if (result.type != 10) ((Value*)out)->FUN_00983480(&result);
 else {
  GASValue local; local.FUN_00980E00(&value,0);
  if (first) local.FUN_00980E50(other);
  else { GASValue copy; copy.FUN_00980E00(&value,0); local.FUN_00980E50(copy); FUN_00980BF0(&copy); }
  if (!local.data[0]) {
   GASObjectParent* par = parent;
   if (par) {
   bool r=par->iface.f13(ctx,name,out);
   FUN_00980BF0(&local);
   if (result.type>=5) result.FUN_00983360();
   if (tmp.type>=5) tmp.FUN_00983360();
   return r;
   }
  }
  out->FUN_00983ED0(&local); FUN_00980BF0(&local);
 }
 if (result.type>=5) result.FUN_00983360();
 if (tmp.type>=5) tmp.FUN_00983360();
 return true;
}



