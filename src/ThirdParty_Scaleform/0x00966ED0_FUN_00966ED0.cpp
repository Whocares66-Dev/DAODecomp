typedef struct { void *unk0; bool (__thiscall *unk4)(void *); } VTable1;
typedef struct { VTable1 *vtable; } Object1;
typedef struct { void *unk0; void (__thiscall *unk4)(void *, int, int, int *); } VTable2;
typedef struct { VTable2 *vtable; } Object2;
typedef struct { void *unk[35]; Object2 *(__thiscall *unk8C)(void *); } VTable3;
typedef struct { VTable3 *vtable; } Object3;
// Checks the embedded interface and forwards an operation to the returned object.
// FUNCTION: 0x00966ED0
void FUN_00966ED0(Object1 *p, int arg, int value)
{
    Object3 *obj = p ? (Object3 *)((char *)p - 16) : 0;
    Object1 *a = (Object1 *)((char *)obj + 16);
    Object3 *b = a ? (Object3 *)((char *)a - 16) : 0;
    Object1 *c = (Object1 *)((char *)b + 16);
    if (c->vtable->unk4(c)) {
        Object2 *d = obj->vtable->unk8C(obj);
        if (d) d->vtable->unk4(d, 32, arg, &value);
    }
}
