struct GASStringNode { int a,b; GASStringNode* lower; };
struct GASString { GASStringNode* node; };
struct GASContext { char pad[0x124]; GASString a,b; };
struct GASValueContext { GASContext* context; unsigned char type; };
void __fastcall FUN_009808A0(int*);
struct State { int unk0,unk4; unsigned char unk8; void FUN_00980E00(const State*, unsigned char); void FUN_00980E50(const State&); };
void __fastcall FUN_00980BF0(State*);
struct Value { unsigned char type, flags; short pad; int data[3]; void FUN_00983360(); void FUN_00983480(const Value*); };
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct GASValue { void FUN_00983ED0(const State*); };
class GASObject { public: virtual void placeholder(); bool vfunction8(GASValueContext*, GASString*, Value*); };
class GASArrayObject : public GASObject { public: bool vfunction14(GASValueContext*, GASString*, Value*); };
struct GASArrayObjectBase { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool f13(GASValueContext*, GASString*, GASValue*); };
struct GASArrayObjectOwner { char pad[16]; GASArrayObjectBase base; };
template<class T, class E> class GASPrototype : public T { public: GASArrayObjectOwner* owner; char pad[0x30]; State state; State other; bool FUN_009B8A60(GASValueContext*, GASString*, GASValue*); };
class GASEnvironment;
// Resolves two prototype properties and delegates other lookups.
// FUNCTION: 0x009B8A60
bool GASPrototype<GASArrayObject,GASEnvironment>::FUN_009B8A60(GASValueContext* context, GASString* name, GASValue* result) {
 GASString* key = &context->context->b;
 bool equal;
 if (context->type > 6) equal = key->node == name->node;
 else { if (!name->node->lower) FUN_009808A0((int*)name->node); equal = key->node->lower == name->node->lower; }
 if (!equal) {
  key = &context->context->a;
  bool equal2;
  if (context->type > 6) equal2 = key->node == name->node;
  else { if (!name->node->lower) FUN_009808A0((int*)name->node); equal2 = key->node->lower == name->node->lower; }
  if (!equal2) return GASArrayObject::vfunction14(context,name,(Value*)result);
 }
 Value tmp; tmp.type = 0; tmp.flags = 0;
 Value val; val.type = 10;
 if (GASObject::vfunction8(context,name,&tmp)) val.FUN_00983480(&tmp);
 if (val.type != 10) ((Value*)result)->FUN_00983480(&val);
 else {
  State s; s.FUN_00980E00(&state,0);
  if (equal) s.FUN_00980E50(other);
  else { State t; t.FUN_00980E00(&state,0); s.FUN_00980E50(t); FUN_00980BF0(&t); }
  GASArrayObjectOwner* parent; if (!s.unk0 && (parent = owner) != 0) { bool r = parent->base.f13(context,name,result); FUN_00980BF0(&s); if(val.type>=5) val.FUN_00983360(); if(tmp.type>=5) tmp.FUN_00983360(); return r; }
  result->FUN_00983ED0(&s); FUN_00980BF0(&s);
 }
 if(val.type>=5) val.FUN_00983360(); if(tmp.type>=5) tmp.FUN_00983360(); return true;
}


