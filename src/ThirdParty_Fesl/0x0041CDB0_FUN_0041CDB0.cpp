typedef void (__cdecl *Callback)(int, int);
// Invokes the callback at offset 8 when both it and the first argument are nonzero.
// FUNCTION: 0x0041CDB0
void __fastcall FUN_0041CDB0(Callback* self, void*, int a, int b)
{
    if (self[2] && a)
        self[2](a, b);
}
