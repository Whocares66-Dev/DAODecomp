typedef struct { void* unk0; void* unk4; bool (__thiscall *unk8)(void*); void (__thiscall *unkC)(void*); void (__thiscall *unk10)(void*); } VTable;
typedef struct { VTable* vtable; } Object;
// Invokes the first operation on each object, then commits or rolls back.
// FUNCTION: 0x00416E90
bool FUN_00416E90(Object** objects, unsigned count) {
    unsigned i = 0;
    for (; i < count; ++i) {
        if (!objects[i]->vtable->unk8(objects[i])) break;
    }
    if (i == count) {
        for (i = 0; i < count; ++i)
            objects[i]->vtable->unkC(objects[i]);
        return true;
    }
    while (i > 0) {
        --i; objects[i]->vtable->unk10(objects[i]);
    }
    return false;
}



