namespace DirtySDK {
// FUNCTION: 0x0044A430
unsigned SocketNtohl(volatile unsigned value) {
    unsigned char* bytes = (unsigned char*)&value;
    unsigned v = value;
    bytes[3] = (unsigned char)v;
    v >>= 8;
    bytes[2] = (unsigned char)v;
    v >>= 8;
    bytes[1] = (unsigned char)v;
    v >>= 8;
    bytes[0] = (unsigned char)v;
    return value;
}
}
