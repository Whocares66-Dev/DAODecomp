typedef void (__thiscall *SeekFn)(void*, int, int);
int __cdecl inflateReset(void*);
// Resets the decompressor and seeks the underlying file to its starting position.
// FUNCTION: 0x00916C70
void __fastcall FUN_00916C70(void* object) {
    int* p = (int*)object;
    p[18] = 0;
    *((char*)object + 0x44) = 0;
    if (inflateReset(p + 1)) { p[18] = 1; return; }
    p[1] = 0; p[2] = 0; p[4] = 0; p[5] = 0;
    void* file = (void*)p[0];
    ((SeekFn)(*(void***)file)[14])(file, p[15], 0);
    p[16] = 0; p[21] = 0; p[20] = 0; p[19] = 0;
}
