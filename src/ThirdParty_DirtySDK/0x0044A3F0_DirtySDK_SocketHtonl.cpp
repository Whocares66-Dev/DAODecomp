namespace DirtySDK {
// FUNCTION: 0x0044A3F0
unsigned int SocketHtonl(unsigned int value) {
    return value >> 24 | (((((unsigned char)value << 8) | (unsigned char)(value >> 8)) << 8 | (unsigned char)(value >> 16)) << 8);
}
}

