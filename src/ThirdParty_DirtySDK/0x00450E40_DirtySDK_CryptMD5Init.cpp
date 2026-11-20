namespace DirtySDK {
struct CryptMD5T {
    int pad[0x48 / 4];
    unsigned count;
    unsigned state[4];
};

// FUNCTION: 0x00450E40
void CryptMD5Init(CryptMD5T* context) {
    context->count = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
}
}
