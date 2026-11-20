typedef void (__thiscall *Callback)(void*, int, int, void*);
typedef struct { Callback* vtable; } Object;
typedef struct { int unk0; Object* unk4; char unk8; } Args;
// Invokes the object's callback when the flag and object are present.
// FUNCTION: 0x00933C10
void FUN_00933C10(Args* arg, int value, ...) {
    if (arg->unk8 && arg->unk4)
        arg->unk4->vtable[1](arg->unk4, 0x40, value, &value + 1);
}
