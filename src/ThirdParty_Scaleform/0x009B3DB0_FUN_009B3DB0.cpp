struct Object { int pad[3]; };
void __fastcall FUN_009B3B40(void* object);
// Clears 100 bytes at 16-byte intervals from the embedded buffer.
// FUNCTION: 0x009B3DB0
Object* __fastcall FUN_009B3DB0(Object* object) {
    int count = 99;
    unsigned char* p = (unsigned char*)object + 0x0d;
    do {
        *p = 0;
        p += 0x10;
        --count;
    } while (count >= 0);
    FUN_009B3B40(object);
    return object;
}
