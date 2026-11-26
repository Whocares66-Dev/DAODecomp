#include <string.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

struct CertKey {
    char pad00[0x18];
    const unsigned char* modulus;
    int modulusLen;
    unsigned int exponent;
};

struct CryptRSA {
    int modLen;
    int expLen;
    unsigned int data[387];
};

// FUNCTION: 0x0044CBD0
static void ProtoSSLRsaRecoverDigest(const CertKey* key, const unsigned char* sig, unsigned int sigLen, unsigned char* out, int outLen) {
    CryptRSA rsa;
    CryptRSAInit(&rsa, key->modulus, key->modulusLen, &key->exponent, 4);
    CryptRSAInitSignature(&rsa, sig, sigLen);
    CryptRSAEncrypt(&rsa);
    memcpy(out, (unsigned char*)rsa.data + ((sigLen & ~1u) - outLen), outLen);
}

int ProtoSSLParseCertificate(void* ssl, void* cert, unsigned char* der, int length) {
    unsigned char digest[20];
    ProtoSSLRsaRecoverDigest((const CertKey*)cert, der, (unsigned int)length, digest, 20);
    return 0;
}

}
