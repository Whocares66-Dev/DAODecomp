#include "DirtySDK/Crypt.h"

namespace DirtySDK {

struct CryptSha1 {
    unsigned int count;
    unsigned int partial;
    unsigned int state[5];
};

// FUNCTION: 0x00450390
static void CryptSha1ToBytes(CryptSha1* ctx, unsigned char* out, unsigned int length) {
    if (length > 20) {
        length = 20;
    }
    for (unsigned int i = 0; i != length; ++i) {
        out[i] = (unsigned char)(ctx->state[i >> 2] >> ((3 - (i & 3)) * 8));
    }
}

void CryptSha1Final(CryptSha1* ctx, unsigned char* out, int length) {
    CryptSha1ToBytes(ctx, out, (unsigned int)length);
}

}
