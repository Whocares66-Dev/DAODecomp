typedef void (__thiscall *Callback)(void*, void*, int, int);
// Forwards a buffer and length to the second virtual function, using the default length when needed.
// FUNCTION: 0x004280D0
void __fastcall FUN_004280D0(void* self, void*, int a, int b, int length, int d)
{
    if (length <= 0) length = *(int*)((char*)self + 0x114);
    (*(Callback**)self)[1](self, (char*)self + 0xd0, length, d);
}
