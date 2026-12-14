#include "PCH/ResourcesPCH.h"
#include "CBWCXor.h"

// Max XOR key length constant in .rdata (0x00AF2674, immediately before CBWCXor::vftable at 0x00AF2678).
// External linkage keeps the non-COMDAT .rdata slot intact as in DAOrigins.exe.
extern const unsigned int kXorMaxKeyLength = 0x100;

inline int CBWCXor::GetSize(unsigned int size, unsigned int *out)
{
    *out = size;
    return 1;
}

inline int CBWCXor::XorInPlace(unsigned char *buffer, unsigned int length, unsigned int *written, unsigned char *error)
{
    unsigned int k = 0;
    unsigned int i = 0;
    if (length > 0)
    {
        do
        {
            buffer[i] ^= key[k];
            k++;
            if (k > keyLimit)
            {
                k = 0;
            }
            i++;
        } while (i < length);
    }
    *written = length;
    return 1;
}

inline int CBWCXor::XorBuffer(unsigned char *source, unsigned int length, unsigned char *destination,
                              unsigned int *written, unsigned char *error)
{
    unsigned int idx = 0;
    for (unsigned int i = 0; i < length; i++)
    {
        destination[i] = (unsigned char)(source[i] ^ key[idx]);
        idx++;
        if (idx > keyLimit)
        {
            idx = 0;
        }
    }
    *written = length;
    return 1;
}

// FUNCTION: 0x004EEED0
int CBWCXor::SetKey(void *data, unsigned int length, unsigned char *status)
{
    return SetState(data, length);
}

// FUNCTION: 0x004EEEF0
int CBWCXor::SetState(void *data, unsigned int length)
{
    if (length < 1)
    {
        return 0;
    }
    if (length > kXorMaxKeyLength)
    {
        length = kXorMaxKeyLength;
    }
    memcpy(key, data, length);
    keyLimit = length;
    return 1;
}

// FUNCTION: 0x004EEF40
int CBWCXor::GetStateSize(unsigned int *out)
{
    *out = keyLimit;
    return 1;
}

// FUNCTION: 0x004EEF60
int CBWCXor::GetState(void *dest)
{
    memcpy(dest, key, keyLimit);
    return 1;
}

// FUNCTION: 0x004EEF80
int CBWCXor::Encrypt(unsigned char *src, unsigned int length, unsigned char *dst, unsigned int *written,
                     unsigned char *error)
{
    return XorBuffer(src, length, dst, written, error);
}

// FUNCTION: 0x004EEFE0
int CBWCXor::EncryptInPlace(unsigned char *buf, unsigned int length, unsigned int *written, unsigned char *error)
{
    return XorInPlace(buf, length, written, error);
}

// FUNCTION: 0x004EF040
int CBWCXor::GetEncryptedSize(unsigned int size, unsigned int *out)
{
    return GetSize(size, out);
}

// FUNCTION: 0x004EF060
CBWCXor::CBWCXor()
{
    keyLimit = kXorMaxKeyLength;
    memset(key, 0, kXorMaxKeyLength);
}

int CBWCXor::Decrypt(unsigned char *src, unsigned int length, unsigned char *dst, unsigned int *written,
                     unsigned char *error)
{
    return XorBuffer(src, length, dst, written, error);
}

int CBWCXor::DecryptInPlace(unsigned char *buf, unsigned int length, unsigned int *written, unsigned char *error)
{
    return XorInPlace(buf, length, written, error);
}

int CBWCXor::GetDecryptedSize(unsigned int size, unsigned int *out)
{
    return GetSize(size, out);
}
