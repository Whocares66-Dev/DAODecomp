namespace DirtySDK {
// FUNCTION: 0x0044EF70
int ProtoAriesSecureGrow(int* secure, int length) {
    if (*secure != 0) {
        length += 8;
    }
    return length;
}
}
