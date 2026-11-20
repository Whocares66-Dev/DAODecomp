namespace DirtySDK {
void CryptArc4Apply(void*);
// FUNCTION: 0x0044EFF0
void ProtoAriesSecureEncrypt(int* p) {
    if (*p != 0) CryptArc4Apply((char*)p + 0x10a);
}
}
