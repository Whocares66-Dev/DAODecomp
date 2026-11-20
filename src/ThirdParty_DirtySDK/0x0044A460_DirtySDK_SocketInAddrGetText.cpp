namespace DirtySDK {
extern char DAT_00C1E608;
void SocketFormatDottedQuad(unsigned char* address, char* text, int size);
// FUNCTION: 0x0044A460
char* SocketInAddrGetText(unsigned int address) {
    int local[4];
    unsigned char* p = (unsigned char*)local;
    unsigned char* q = p + 4;
    q[3] = (unsigned char)address;
    address >>= 8;
    q[2] = (unsigned char)address;
    address >>= 8;
    q[1] = (unsigned char)address;
    address >>= 8;
    q[0] = (unsigned char)address;
    SocketFormatDottedQuad(p, &DAT_00C1E608, 20);
    return &DAT_00C1E608;
}
}
