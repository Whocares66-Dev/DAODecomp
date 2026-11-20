struct Object;
struct ObjectVTable { void (__fastcall * volatile addRef)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { char pad[8]; ObjectVTable* vtable; };
struct GArrayDataBase_Outer { Object** data; unsigned size; unsigned capacity; void FUN_00981420(); };
struct GArrayOwner { char pad[0x84]; GArrayDataBase_Outer array; void FUN_009814D0(Object*); };
__forceinline Object** grow(GArrayDataBase_Outer* a) { if ((unsigned)a->data >= a->capacity) a->FUN_00981420(); return a->data; }
// Adds an object to the array while maintaining its reference count.
// FUNCTION: 0x009814D0
void GArrayOwner::FUN_009814D0(Object* p) {
    if (p) p->vtable->addRef(p);
    array.data = (Object**)((char*)array.data + 4);
    Object** slot = grow(&array);
    if (slot) { if (p) { ObjectVTable* t = p->vtable; t->addRef(p); } *slot = p; }
    if (p) p->vtable->release(p, 0);
}
