struct FeslVtable {
    void* slots[13];
    void (__thiscall *invoke)(void*, int, int, int, int);
};
// Forwards three arguments to virtual slot 0x34 with a zero third argument.
// FUNCTION: 0x004431B0
void __fastcall FUN_004431B0(FeslVtable** self, void*, int a, int b, int c) {
    (*self)->invoke(self, a, b, 0, c);
}
