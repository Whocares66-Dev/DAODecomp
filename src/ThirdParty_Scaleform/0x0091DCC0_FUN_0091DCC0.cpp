struct FUN_0091DCC0 {
    int* Get(unsigned char flags);
};
// FUNCTION: 0x0091DCC0
int* FUN_0091DCC0::Get(unsigned char flags) {
    int* result = 0;
    if ((flags & 0x80) == 0) {
        int* p = *(int**)((char*)this + 0x10);
        p = *(int**)((char*)p + 0x18);
        if (p != 0 && *(unsigned char*)((char*)p + 0x14) == 0)
            result = p;
    }
    return result;
}
