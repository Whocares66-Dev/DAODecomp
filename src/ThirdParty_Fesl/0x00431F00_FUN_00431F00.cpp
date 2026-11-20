typedef void (__thiscall *Callback)(void*, int, int);
// Invokes the callback in slot 1 with event 2.
// FUNCTION: 0x00431F00
void __fastcall FUN_00431F00(void** object)
{
    void* target = object[1];
    Callback* vtable = *(Callback**)target;
    vtable[1](target, 2, 0);
}
