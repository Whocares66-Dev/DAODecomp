// Clears the 0x36-byte object fields shown by the original stores.
// FUNCTION: 0x009449A0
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
