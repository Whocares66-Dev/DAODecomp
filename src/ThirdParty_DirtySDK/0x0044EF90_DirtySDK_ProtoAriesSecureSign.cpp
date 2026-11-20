namespace DirtySDK {
struct CryptMD5T {
    int pad[0x48 / 4];
    unsigned count;
    unsigned state[4];
};
void CryptMD5Init(CryptMD5T* context);
void CryptMD5Update(CryptMD5T* context, const void* data, int length);
void CryptMD5Final(CryptMD5T* context, void* digest, int length);

// FUNCTION: 0x0044EF90
int ProtoAriesSecureSign(int* secure, const void* message, int capacity) {
    CryptMD5T context;
    int length = capacity - 8;
    if (*secure != 0) {
        if (length < 0)
            return -1;
        CryptMD5Init(&context);
        CryptMD5Update(&context, message, length);
        CryptMD5Final(&context, (char*)message + length, 8);
    }
    return 0;
}
}
