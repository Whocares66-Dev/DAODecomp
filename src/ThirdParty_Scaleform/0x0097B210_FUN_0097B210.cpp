__forceinline int IsType(unsigned n) {
    switch (n) {
    case 2: case 3: case 4: case 5: return 1;
    default: return 0;
    }
}
// Returns the object when its virtual type code is between 2 and 5.
// FUNCTION: 0x0097B210
void* __fastcall FUN_0097B210(void* p) {
    int (__thiscall ***v)(void*) = (int (__thiscall ***)(void*))p;
    unsigned char b = (unsigned char)IsType((*v)[37](p));
    return b ? p : 0;
}


