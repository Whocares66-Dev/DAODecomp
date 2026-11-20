typedef struct { bool FUN_0094F280(); char pad[0x30]; } Entry;
typedef struct { void FUN_00956C00(int, int); int pad[0x8f8/4]; Entry entries[1]; } Owner;
typedef struct { void **vtable; } Object;
// Checks an indexed entry and forwards the object's virtual result.
// FUNCTION: 0x00958050
void __fastcall FUN_00958050(Owner* self, void*, int index, Object* object)
{
    if (self->entries[index].FUN_0094F280()) {
        int value = 0;
        if (object) value = ((int (__thiscall *)(Object*))object->vtable[0x120/4])(object);
        self->FUN_00956C00(index, value);
    }
}
