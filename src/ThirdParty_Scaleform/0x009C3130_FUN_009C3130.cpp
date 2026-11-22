#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct Node { int pad[2]; int value; };
struct Context { char pad[0x124]; Node* a; Node* b; };
struct Arg { Context* context; unsigned char type; };
void __fastcall FUN_009808A0(Node*);
void __fastcall FUN_00983480(Value*, void*, const Value*);
void __fastcall FUN_00980BF0(State*);
struct GASValue { int data[3]; void FUN_00980E00(const GASValue*, unsigned char); void FUN_00980E50(const GASValue&); void FUN_00983ED0(const GASValue*); };
struct GASObject;
struct ParentInterface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool f13(Arg*, Node**, GASValue*); };
struct Parent { char pad[16]; ParentInterface iface; };
struct GASObject { char pad0[4]; Parent* parent; char pad8[0x48]; GASValue val; GASValue other; bool vfunction14(Arg*, Node**, GASValue*); bool vfunction8(Arg*, Node**, Value*); };
struct GASDate {};
template<class T, class U> struct GASPrototype : GASObject { bool FUN_009C3130(Arg*, Node**, GASValue*); };
// Looks up either of two special values, falling back to the object or its parent.
// FUNCTION: 0x009C3130
bool GASPrototype<GASDate,GASEnvironment>::FUN_009C3130(Arg* arg, Node** key, GASValue* out) {
 Node** p = &arg->context->b;
 bool first;
 if (arg->type > 6) first = *p == *key;
 else { if ((*key)->value == 0) FUN_009808A0(*key); first = (*p)->value == (*key)->value; }
 if (!first) {
  p = &arg->context->a;
  bool second;
  if (arg->type > 6) second = *p == *key;
  else { if ((*key)->value == 0) FUN_009808A0(*key); second = (*p)->value == (*key)->value; }
  if (!second) return GASObject::vfunction14(arg,key,out);
 }
 int vStorage[4], tmpStorage[4];
 Value& v = *(Value*)vStorage; Value& tmp = *(Value*)tmpStorage;
 tmp.type = 0; tmp.pad[0] = 0; v.type = 10;
 if (GASObject::vfunction8(arg,key,&tmp)) ((void (__thiscall*)(Value*, const Value*))FUN_00983480)(&v,&tmp);
 if (v.type != 10) ((void (__thiscall*)(Value*, const Value*))FUN_00983480)((Value*)out,&v);
 else {
  GASValue s; s.FUN_00980E00(&val,0);
  if (first) s.FUN_00980E50(other);
  else { GASValue t; t.FUN_00980E00(&val,0); s.FUN_00980E50(t); FUN_00980BF0((State*)&t); }
  Parent* par;
  if (!s.data[0] && (par = parent) != 0) {
   bool result = par->iface.f13(arg,key,out);
   FUN_00980BF0((State*)&s);
   if (v.type >= 5) v.FUN_00983360();
   if (tmp.type >= 5) tmp.FUN_00983360();
   return result;
  }
  out->FUN_00983ED0(&s); FUN_00980BF0((State*)&s);
 }
 if (v.type >= 5) v.FUN_00983360();
 if (tmp.type >= 5) tmp.FUN_00983360();
 return true;
}


