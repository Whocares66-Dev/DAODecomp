// Clears three fields at +0x1c, +0x20, +0x24 and then resets the base block through FUN_009449A0; returns this.

// Clears the 0x36-byte object fields shown by the original stores.
void __fastcall FUN_009449A0(unsigned int* p) {
    p[2] = 0;
    p[1] = 0;
    p[0] = 0;
    p[6] = 0;
    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    *((unsigned char*)p + 0x34) = 0;
    *((unsigned char*)p + 0x35) = 0;
}

// FUNCTION: 0x0094CA60
unsigned int* __fastcall FUN_0094CA60(unsigned int* p) {
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    FUN_009449A0(p);
    return p;
}
