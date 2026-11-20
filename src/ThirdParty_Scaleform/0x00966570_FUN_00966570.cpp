typedef void (__thiscall *FirstCallback)(void*);
typedef void (__fastcall *SecondCallback)(void*, int);
extern unsigned char __cdecl FUN_0093DC70(int, int, void*, void*, int, int);
// Invokes callbacks around an operation using fields of the object.
// FUNCTION: 0x00966570
unsigned char __fastcall FUN_00966570(char* obj, int, int a, int b, int c, int d) {
    void* p;
    if (obj) { (**(FirstCallback**)(obj + 8))(obj); p = obj + 0x6c; } else { p = 0; }
    unsigned char result = FUN_0093DC70(a, b, p, obj + 0xc4, c, d);
    if (obj) (*(SecondCallback**)(obj + 8))[1](obj, 0);
    return result;
}
