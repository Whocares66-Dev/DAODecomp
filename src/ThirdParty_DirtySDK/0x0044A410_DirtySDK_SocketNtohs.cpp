namespace DirtySDK {
union SocketWord {
    unsigned short word;
    struct {
        unsigned char lo;
        unsigned char hi;
    } bytes;
};

// FUNCTION: 0x0044A410
unsigned short SocketNtohs(unsigned short value) {
    SocketWord result;
    result.bytes.hi = (unsigned char)value;
    result.bytes.lo = (unsigned char)(value >> 8);
    return result.word;
}
}
