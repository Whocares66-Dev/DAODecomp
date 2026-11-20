typedef void (__thiscall *Callback)(void*, int, int);
// Invokes the callback in slot 1 with event 4.
// FUNCTION: 0x00431EC0
void __fastcall FUN_00431EC0(void** object)
{
    void* target = object[1];
    Callback* vtable = *(Callback**)target;
    vtable[1](target, 4, 0);
}
