// The interface header declares a one-pointer view of the calling context.
#define GASEnvironment GASInterfaceEnvironment
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
#undef GASEnvironment
struct GASInterfaceEnvironment { char* unk0; };
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct FunctionRef {
 void* object;
 void* frame;
 unsigned char flags;
 void FUN_00980E00(const FunctionRef*, unsigned char);
 void FUN_00980E50(const FunctionRef&);
};
struct TaggedValue : GASValue {
 void FUN_00983480(const GASValue*);
 void FUN_00983ED0(const FunctionRef*);
};
void __fastcall FUN_009808A0(int*);
void __fastcall FUN_00980BF0(FunctionRef*);
struct GASStringNode { int a,b; int hash; };
struct GASString { GASStringNode* node; };
struct Context : GASInterfaceEnvironment { unsigned char version; };
struct GASObject;
struct GASObjectParent { char pad[0x10]; };
struct GASObject { char pad0[4]; GASObjectParent* parent; char pad8[0x1c]; FunctionRef value; FunctionRef other; bool vfunction14(Context*, GASString*, GASValue*); bool vfunction8(Context*, GASString*, GASValue*); };
template<class T, class U> struct GASPrototype : GASObject { bool FUN_009B9590(Context*, GASString*, GASValue*); };
struct GASBitmapData;
// Resolves two special properties before falling back to the object implementation.
// FUNCTION: 0x009B9590
bool GASPrototype<GASBitmapData,GASEnvironment>::FUN_009B9590(Context* ctx, GASString* name, GASValue* out) {
 GASString* p = reinterpret_cast<GASString*>(ctx->unk0 + 0x128);
 bool first;
 if (ctx->version > 6) first = p->node == name->node;
 else { if (!name->node->hash) FUN_009808A0((int*)name->node); first = p->node->hash == name->node->hash; }
 if (!first) {
  p = reinterpret_cast<GASString*>(ctx->unk0 + 0x124);
  bool second;
  if (ctx->version > 6) second = p->node == name->node;
  else { if (!name->node->hash) FUN_009808A0((int*)name->node); second = p->node->hash == name->node->hash; }
  if (!second) return GASObject::vfunction14(ctx,name,out);
 }
 TaggedValue tmp; tmp.type=0; reinterpret_cast<unsigned char*>(&tmp)[1]=0;
 TaggedValue result; result.type=10;
 if (GASObject::vfunction8(ctx,name,&tmp)) result.FUN_00983480(&tmp);
 if (result.type != 10) static_cast<TaggedValue*>(out)->FUN_00983480(&result);
 else {
  FunctionRef local; local.FUN_00980E00(&value,0);
  if (first) local.FUN_00980E50(other);
  else { FunctionRef copy; copy.FUN_00980E00(&value,0); local.FUN_00980E50(copy); FUN_00980BF0(&copy); }
  if (!local.object) {
   GASObjectParent* par = parent;
   if (par) {
   bool r=reinterpret_cast<GASObjectInterface*>(par + 1)->vf13(ctx, reinterpret_cast<char*>(name), out);
   FUN_00980BF0(&local);
   if (result.type>=5) result.FUN_00983360();
   if (tmp.type>=5) tmp.FUN_00983360();
   return r;
   }
  }
  static_cast<TaggedValue*>(out)->FUN_00983ED0(&local); FUN_00980BF0(&local);
 }
 if (result.type>=5) result.FUN_00983360();
 if (tmp.type>=5) tmp.FUN_00983360();
 return true;
}



