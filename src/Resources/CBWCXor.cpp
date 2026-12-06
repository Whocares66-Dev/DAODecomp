#include "PCH/ResourcesPCH.h"
#include "CBWCXor.h"

// Max XOR key length constant in .rdata (0x00AF2674, immediately before CBWCXor::vftable at 0x00AF2678).
// External linkage keeps the non-COMDAT .rdata slot intact as in DAOrigins.exe.
extern const unsigned int kXorMaxKeyLength = 0x100;

__forceinline int CBWCXor::GetSize(unsigned int size, unsigned int *out)
{
    *out = size;
    return 1;
}

__forceinline int CBWCXor::XorInPlace(void *buf, unsigned int length, unsigned int *written, unsigned char *error)
{
    unsigned char *buffer = static_cast<unsigned char *>(buf);
    unsigned int k = 0;
    unsigned int i = 0;
    unsigned char *key = (unsigned char *)body;
    if (length > 0)
    {
        do
        {
            buffer[i] ^= key[k];
            k++;
            if (k > unk104)
            {
                k = 0;
            }
            i++;
        } while (i < length);
    }
    *written = length;
    return 1;
}

__forceinline int CBWCXor::XorBuffer(void *src, unsigned int length, void *dst, unsigned int *written,
                                     unsigned char *error)
{
    const unsigned char *source = static_cast<const unsigned char *>(src);
    unsigned char *destination = static_cast<unsigned char *>(dst);
    unsigned int idx = 0;
    for (unsigned int i = 0; i < length; i++)
    {
        destination[i] = (unsigned char)(source[i] ^ ((unsigned char *)body)[idx]);
        idx++;
        if (idx > unk104)
        {
            idx = 0;
        }
    }
    *written = length;
    return 1;
}

// From src/Resources/0x004EEED0_CBWCXor_SetKey.cpp
// FUNCTION: 0x004EEED0
int CBWCXor::SetKey(void *data, unsigned int length, unsigned char *status)
{
    return SetState(data, length);
}

// From src/Resources/0x004EEEF0_CBWCXor_SetState.cpp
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
    memcpy(&body, data, length);
    unk104 = length;
    return 1;
}

// From src/Resources/0x004EEF40_CBWCXor_GetStateSize.cpp
// FUNCTION: 0x004EEF40
int CBWCXor::GetStateSize(unsigned int *out)
{
    *out = unk104;
    return 1;
}

// From src/Resources/0x004EEF60_CBWCXor_GetState.cpp
// FUNCTION: 0x004EEF60
int CBWCXor::GetState(void *dest)
{
    memcpy(dest, &body, unk104);
    return 1;
}

// From src/Resources/0x004EEF80_CBWCXor_Encrypt.cpp
// FUNCTION: 0x004EEF80
int CBWCXor::Encrypt(void *src, unsigned int length, void *dst, unsigned int *written, unsigned char *error)
{
    return XorBuffer(src, length, dst, written, error);
}

// From src/Resources/0x004EEFE0_CBWCXor_EncryptInPlace.cpp
// FUNCTION: 0x004EEFE0
int CBWCXor::EncryptInPlace(void *buf, unsigned int length, unsigned int *written, unsigned char *error)
{
    return XorInPlace(buf, length, written, error);
}

// From src/Resources/0x004EF040_CBWCXor_GetEncryptedSize.cpp
// FUNCTION: 0x004EF040
int CBWCXor::GetEncryptedSize(unsigned int size, unsigned int *out)
{
    return GetSize(size, out);
}

// From src/Resources/0x004EF060_CBWCXor_CBWCXor.cpp
// FUNCTION: 0x004EF060
CBWCXor::CBWCXor()
{
    unk104 = kXorMaxKeyLength;
    memset(&body, 0, kXorMaxKeyLength);
}

int CBWCXor::Decrypt(void *src, unsigned int length, void *dst, unsigned int *written, unsigned char *error)
{
    return XorBuffer(src, length, dst, written, error);
}

int CBWCXor::DecryptInPlace(void *buf, unsigned int length, unsigned int *written, unsigned char *error)
{
    return XorInPlace(buf, length, written, error);
}

int CBWCXor::GetDecryptedSize(unsigned int size, unsigned int *out)
{
    return GetSize(size, out);
}
