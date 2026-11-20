typedef void (__thiscall *Callback)(void*, int, int);
// Invokes the callback in slot 1 with event 9.
// FUNCTION: 0x00431D60
void __fastcall FUN_00431D60(void** object)
{
    void* target = object[1];
    Callback* vtable = *(Callback**)target;
    vtable[1](target, 9, 0);
}
