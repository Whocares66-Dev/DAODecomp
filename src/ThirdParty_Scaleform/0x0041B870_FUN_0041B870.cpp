typedef struct { void **vtable; } Object;
extern Object *DAT_00C1D9B8;

// Tests an object's virtual predicate and forwards it to the global handler.
// FUNCTION: 0x0041B870
int __stdcall FUN_0041B870(Object *object)
{
    if (object && ((bool (__thiscall *)(Object *))object->vtable[2])(object) && DAT_00C1D9B8)
        return ((int (__thiscall *)(Object *, Object *))DAT_00C1D9B8->vtable[1])(DAT_00C1D9B8, object);
    return 0;
}
