struct Source;
struct Object;
struct Target { void FUN_00983EA0(Source*); };
struct GASValue { void FUN_00984200(Object*); };
struct Holder09333B0 { char* ptr; char flag; char pad[7]; char* GetOffset(); };
char* Holder09333B0::GetOffset() { if (flag) { if (ptr) return ptr + 0x10; } else if (ptr) return ptr + 0x6c; return 0; }
struct Interface;
struct ContextVtable { char pad[0x290]; Object* unk290; };
struct Context { ContextVtable* vtable; };
struct InterfaceVtable { void* p0; void* p4; int (__thiscall *type)(Interface*); void* pad[8]; bool (__thiscall *test)(Interface*, Context*, int, int); };
struct Interface { InterfaceVtable* vtable; };
struct Source { char pad[0x6c]; Interface iface; };
struct Object { char pad[0x10]; Interface iface; };
struct List { Holder09333B0* items; int count; };
struct FUN_00933730_Class { char pad[0x74]; Source* source; Context context; bool FUN_00933730(int, GASValue*, List*); };
// Searches the list and fallback objects for a matching interface.
// FUNCTION: 0x00933730
bool FUN_00933730_Class::FUN_00933730(int arg, GASValue* result, List* list) {
 if (!result) return false;
 if (list) {
  for (int i = list->count - 1; i >= 0; --i) {
   Interface* p = (Interface*)list->items[i].GetOffset();
   if (p && p->vtable->test(p, &context, arg, 0)) {
    switch (p->vtable->type(p)) {
    case 2: case 3: case 4: case 5:
     ((Target*)result)->FUN_00983EA0((Source*)((char*)p - 0x6c)); break;
    default: result->FUN_00984200((Object*)((char*)p - 0x10)); break;
    }
    return true;
   }

  }
 }
 if (source) {
  if (source->iface.vtable->test(&source->iface, &context, arg, 0)) {
   ((Target*)result)->FUN_00983EA0(source);
   return true;
  }
  Object* object = context.vtable->unk290;
  if (object && object->iface.vtable->test(&object->iface, &context, arg, 0)) {
   result->FUN_00984200(object);
   return true;
  }
 }
 return false;
}



