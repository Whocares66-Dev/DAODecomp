void* __stdcall GMemory_Alloc(unsigned int size);

// Initializes one of two Scaleform allocation headers.
// FUNCTION: 0x009AF2A0
void __stdcall FUN_009AF2A0(unsigned int size, int mode)
{
    volatile unsigned int* p = (volatile unsigned int*)GMemory_Alloc(size);
    *p ^= ((*p ^ size) & 0x0fffffff);
    unsigned int header = *p & 0x0fffffff;
    if (mode == 0) {
        *p = header | 0xc0000000;
        *((volatile unsigned char*)p + 0x1c) = 0;
        *((volatile unsigned short*)((char*)p + 0x1a)) = 0;
        *((volatile unsigned char*)p + 0x1d) = 0;
        *((volatile unsigned short*)((char*)p + 0x16)) = 0;
        *((volatile unsigned short*)((char*)p + 0x14)) = 0;
        ((volatile unsigned int*)p)[3] = 0;
        ((volatile unsigned int*)p)[4] = 0;
        ((volatile unsigned int*)p)[2] = 0;
        return;
    }
    *p = header | 0x40000000;
    p[1] = 0;
    *((volatile unsigned short*)((char*)p + 0x26)) = 0;
    *((volatile unsigned short*)((char*)p + 0x28)) = 0;
    p[6] = 0;
    p[5] = 0;
    p[8] = 0;
    ((volatile unsigned int*)p)[3] = 0;
    ((volatile unsigned int*)p)[4] = 0;
    ((volatile unsigned int*)p)[2] = 0;
}
