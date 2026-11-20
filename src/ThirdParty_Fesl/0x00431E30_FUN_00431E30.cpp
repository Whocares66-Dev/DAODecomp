// Invokes the callback at slot 4 with event 7.
// FUNCTION: 0x00431E30
void __fastcall FUN_00431E30(void** context)
{
    void* callback = context[1];
    void** vtable = *(void***)callback;
    ((void (__thiscall *)(void*, int, int))vtable[1])(callback, 7, 0);
}
