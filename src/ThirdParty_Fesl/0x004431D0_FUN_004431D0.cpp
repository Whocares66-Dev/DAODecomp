typedef void (__thiscall *FeslVirtualMethod)(void*, int, int, int, int);
// Forwards three arguments to virtual slot 0x3c with a zero inserted.
// FUNCTION: 0x004431D0
void __fastcall FUN_004431D0(void* self, void*, int a, int b, int c) {
    FeslVirtualMethod* vtable = *(FeslVirtualMethod**)self;
    vtable[15](self, a, b, 0, c);
}
