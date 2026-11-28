#include "CBWCXor.h"

// From src/Resources/0x004EEED0_CBWCXor_SetKey.cpp
// FUNCTION: 0x004EEED0
int CBWCXor::SetKey(void *data, unsigned int length, int unused)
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
    if (length > 0x100)
    {
        length = 0x100;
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
int CBWCXor::Encrypt(const unsigned char *source, unsigned int length, unsigned char *destination,
                     unsigned int *written, unsigned char *error)
{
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

// From src/Resources/0x004EEFE0_CBWCXor_EncryptInPlace.cpp
// FUNCTION: 0x004EEFE0
int CBWCXor::EncryptInPlace(unsigned char *buffer, unsigned int length, unsigned int *written, unsigned char *error)
{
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

// From src/Resources/0x004EF040_CBWCXor_GetEncryptedSize.cpp
// FUNCTION: 0x004EF040
int CBWCXor::GetEncryptedSize(unsigned int size, unsigned int *out)
{
    *out = size;
    return 1;
}

// From src/Resources/0x004EF060_CBWCXor_CBWCXor.cpp
// FUNCTION: 0x004EF060
CBWCXor::CBWCXor()
{
    unk104 = 0x100;
    memset(&body, 0, 0x100);
}
