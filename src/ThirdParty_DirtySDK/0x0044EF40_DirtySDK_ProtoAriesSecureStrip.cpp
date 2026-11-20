namespace DirtySDK {
// FUNCTION: 0x0044EF40
int ProtoAriesSecureStrip(int* packet, int length) {
    if (*packet != 0) {
        if (packet[1] != 0) {
            if (length >= 8) length = length - 8;
        }
    }
    return length;
}
}
