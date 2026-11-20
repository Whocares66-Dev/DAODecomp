namespace DirtySDK {
struct CryptSha1T {
    unsigned count;
    unsigned count2;
    unsigned state0;
    unsigned state1;
    unsigned state2;
    unsigned state3;
    unsigned state4;
};

// FUNCTION: 0x004505A0
void CryptSha1Init(CryptSha1T* ctx) {
    ctx->count = 0;
    ctx->count2 = 0;
    ctx->state0 = 0x67452301;
    ctx->state1 = 0xefcdab89;
    ctx->state2 = 0x98badcfe;
    ctx->state3 = 0x10325476;
    ctx->state4 = 0xc3d2e1f0;
}
}
