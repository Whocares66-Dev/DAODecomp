typedef void (__thiscall *Callback)(void*, int, int);

// Calls the callback in slot 1 when the flag is set.
// FUNCTION: 0x00431EA0
void __fastcall FUN_00431EA0(void* object)
{
    if (*((char*)object + 0x14)) {
        void* target = *(void**)((char*)object + 4);
        (*(Callback**)target)[1](target, 15, 0);
    }
}
