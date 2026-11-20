namespace DirtySDK {
struct CryptArc4T {
    unsigned char state[256];
    unsigned char walk;
    unsigned char swap;
};

// RC4 key schedule: 256-byte state, key, key length, iteration count.
// FUNCTION: 0x0044F010
void CryptArc4Init(CryptArc4T* st, const unsigned char* key, int keyLen, int iter) {
    unsigned int i;
    unsigned char k;
    if (iter < 1) iter = 1;
    st->walk = 0;
    st->swap = 0;
    for (i = 0; i < 256; i++) st->state[i] = (unsigned char)i;
    if (keyLen > 0) {
        for (k = 0; iter > 0; iter--) {
            for (i = 0; i < 256; i++) {
                unsigned char t = st->state[i];
                k += key[i % (unsigned int)keyLen] + t;
                st->state[i] = st->state[k];
                st->state[k] = t;
            }
        }
    }
}
}
