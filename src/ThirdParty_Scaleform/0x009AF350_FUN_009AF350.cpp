struct FUN_Holder {
    unsigned flags;
    unsigned count;
    char pad[0x14];
    unsigned char smallCount;
    char pad2;
    unsigned char data[1];
    bool Check();
};

// FUNCTION: 0x009AF350
bool FUN_Holder::Check()
{
    bool small = (flags >> 31) != 0;
    unsigned n = small ? smallCount : count;
    if (n > 0) {
        unsigned char* e = small ? (unsigned char*)this + 0x1e : (unsigned char*)this + 0x2a;
        return (e[n * 8 - 1] & 1) && (*(unsigned short*)(e + n * 8 - 4) & 0xf000);
    }
    return false;
}
