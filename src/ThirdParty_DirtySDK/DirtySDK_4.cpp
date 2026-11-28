#include <string.h>
#include <windows.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace DirtySDK
{
struct NetCritT
{
    DWORD threadId;
    LONG recursion;
    LONG locked;
    CRITICAL_SECTION section;
};
extern NetCritT g_netCrit;
struct Result
{
    int value;
};

namespace DirtySDK
{

// From src/ThirdParty_DirtySDK/0x00444A50_DirtySDK_NetCritTry.cpp
// FUNCTION: 0x00444A50
Result NetCritTry(NetCritT *crit)
{
    if (!crit)
        crit = &g_netCrit;
    if (crit->threadId != GetCurrentThreadId())
    {
        if (InterlockedExchange(&crit->locked, 1))
        {
            Result failure = {0};
            return failure;
        }
        EnterCriticalSection(&crit->section);
        crit->threadId = GetCurrentThreadId();
    }
    Result result = {1};
    crit->recursion += result.value;
    return result;
}
} // namespace DirtySDK

// From src/ThirdParty_DirtySDK/0x0044CBD0_DirtySDK_ProtoSSLRsaRecoverDigest.cpp
struct CertKey
{
    char pad00[0x18];
    const unsigned char *modulus;
    int modulusLen;
    unsigned int exponent;
};

struct CryptRSA
{
    int modLen;
    int expLen;
    unsigned int data[387];
};

// FUNCTION: 0x0044CBD0
static void ProtoSSLRsaRecoverDigest(const CertKey *key, const unsigned char *sig, unsigned int sigLen,
                                     unsigned char *out, int outLen)
{
    CryptRSA rsa;
    CryptRSAInit(&rsa, key->modulus, key->modulusLen, &key->exponent, 4);
    CryptRSAInitSignature(&rsa, sig, sigLen);
    CryptRSAEncrypt(&rsa);
    memcpy(out, (unsigned char *)rsa.data + ((sigLen & ~1u) - outLen), outLen);
}

// From src/ThirdParty_DirtySDK/0x0044CC40_DirtySDK_ProtoSSLAsn1ReadLength.cpp
// FUNCTION: 0x0044CC40
static const unsigned char *ProtoSSLAsn1ReadLength(const unsigned char *data, const unsigned char *end,
                                                   unsigned int *tag, unsigned int *length)
{
    if (length != 0)
    {
        *length = 0;
    }
    if (tag != 0)
    {
        *tag = 0;
    }
    if (data == 0)
    {
        return 0;
    }
    if (data == end)
    {
        return 0;
    }
    if (tag != 0)
    {
        *tag = *data;
    }
    ++data;
    if (data == end)
    {
        return 0;
    }
    unsigned int val = *data++;
    if (val > 0x7f)
    {
        int count = val & 0x7f;
        val = 0;
        while (count > 0)
        {
            if (data == end)
            {
                return 0;
            }
            val = (val << 8) | *data++;
            --count;
        }
    }
    if (length != 0)
    {
        *length = val;
    }
    return data;
}

int ProtoSSLParseCertificate(void *ssl, void *cert, unsigned char *der, int length)
{
    unsigned int tag = 0;
    unsigned int len = 0;
    const unsigned char *p = ProtoSSLAsn1ReadLength(der, der + length, &tag, &len);
    unsigned char digest[20];
    ProtoSSLRsaRecoverDigest((const CertKey *)cert, der, (unsigned int)length, digest, 20);
    return p != 0 ? (int)len : -1;
}

} // namespace DirtySDK
