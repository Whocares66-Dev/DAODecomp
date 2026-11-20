namespace DirtySDK {
// FUNCTION: 0x0044A3E0
unsigned short SocketHtons(unsigned short value) {
    return (unsigned short)(((unsigned char)value << 8) | (unsigned char)(value >> 8));
}
}
