namespace DirtySDK {
int SocketSendto(int socket, int data, int length, int flags, int address, int addressLength);
// FUNCTION: 0x0044F660
int ProtoUdpSend(int* socket, int data, int length, int address, int flags) {
    if (*socket == 0) return -1;
    return SocketSendto(*socket, data, length, 0, address, 0x10);
}
}
