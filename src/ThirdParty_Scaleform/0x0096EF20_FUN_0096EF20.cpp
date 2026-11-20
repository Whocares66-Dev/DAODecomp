namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char flag; };
struct Object;
struct ObjectOps { void (__fastcall *first)(Object*); void (__fastcall *second)(Object*, int); };
struct Object { int pad[2]; ObjectOps* ops; };
struct Context {
    int pad[4]; Ref* ref; Object* object;
    Object** FUN_0096EF20(Object** out);
};
// Releases an unused reference and returns the retained object through the output pointer.
// FUNCTION: 0x0096EF20
Object** Context::FUN_0096EF20(Object** out) {
    if (object && !ref->flag) {
        Ref* pRef = ref;
        if (pRef && --pRef->count == 0) GMemory::Free(pRef);
        ref = 0;
        object = 0;
    }
    Object* p = object;
    if (p) { p->ops->first(p); p->ops->first(p); }
    *out = p;
    if (p) p->ops->second(p, 0);
    return out;
}

