// Clears six words and two trailing flags.
// FUNCTION: 0x009DC6D0
unsigned* __fastcall FUN_009DC6D0(unsigned* p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    ((unsigned char*)p)[24] = 0;
    ((unsigned char*)p)[25] = 0;
    return p;
}
