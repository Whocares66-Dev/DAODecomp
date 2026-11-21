#include <intrin.h>
struct Ref;
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct Item { void** vtable; int unk4; ItemOps* unk8; void FUN_00964E30(float); void FUN_00965C90(Ref); };
struct Context { void FUN_00965B60(void*, void*, int); Item** FUN_00966F30(Item**); };

struct GASEnvironment;
struct Ref { int x; Ref(const Ref& r) : x(r.x) {} };
struct GASValue { Ref FUN_00983980(GASEnvironment*, int) const; float FUN_00983A20(GASEnvironment*) const; };
struct Names { char pad[0x230]; void* unk230; void* unk234; };
struct Arg { Names* names; };
struct Name { char pad[0x10]; unsigned unk10; };
struct GASObject { bool vfunction13(Arg*, Name**, GASValue*, void*); };
struct GASMovieClipObject : GASObject { bool FUN_0096A240(Arg*, Name**, GASValue*, void*); };
// Updates the clip for special names before delegating the assignment.
// FUNCTION: 0x0096A240
bool GASMovieClipObject::FUN_0096A240(Arg* arg, Name** name, GASValue* value, void* extra) {
 Context* ctx = (Context*)((char*)this - 0x10);
 Item* temp;
 ctx->FUN_00966F30(&temp);
 Item* item = temp;
 _ReadWriteBarrier();
 if (!item || ((Item* (__thiscall *)(Item*))item->vtable[0x54/4])(item) != item)
   ctx->FUN_00965B60(arg, name, 0);
 if (item && ((unsigned char)((*name)->unk10 >> 31) & 1)) {
   if (*name == arg->names->unk230) {
     item->FUN_00965C90(value->FUN_00983980(((GASEnvironment* (__thiscall *)(Item*))item->vtable[0x5c/4])(item), -1));
   } else if (*name == arg->names->unk234) {
     float f = value->FUN_00983A20(((GASEnvironment* (__thiscall *)(Item*))item->vtable[0x5c/4])(item));
     item->FUN_00964E30(f);
   }
 }
 bool result = GASObject::vfunction13(arg, name, value, extra);
 if (item) item->unk8->second(item, 0);
 return result;
}



