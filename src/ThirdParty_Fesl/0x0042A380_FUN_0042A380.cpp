// Forwards the argument and an empty local buffer to virtual slot 6.
// FUNCTION: 0x0042A380
void __fastcall FUN_0042A380(void* self, void*, int arg) {
    void (__thiscall *fn)(void*, int, void*) = (*(void (__thiscall***)(void*, int, void*))self)[6];
    int buffer[4];
    *(char*)buffer = 0;
    fn(self, arg, buffer);
}
