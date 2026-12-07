// TOOLCHAIN: rtm
#include "DirtySDK/ProtoAriesSecure.h"
#include <string.h>

namespace DirtySDK
{
// FUNCTION: 0x0044ED70
int ProtoAriesGetSecureState(const unsigned int *key, unsigned int *keyOut, unsigned int *ticketOut)
{
    if (keyOut)
        memcpy(keyOut, key, 0x20);
    if (ticketOut)
        memcpy(ticketOut, key + 8, 0x34);
    return 1;
}

// FUNCTION: 0x0044EDB0
int ProtoAriesSecureInit(ProtoAriesSecureState *state, const unsigned char *key)
{
    state->enabled = 0;
    if (key)
    {
        state->enabled = 1;
        state->received = 0;
        CryptArc4Init(&state->send, key, 0x10, -1);
        CryptArc4Init(&state->recv, key + 0x10, 0x10, -1);
    }
    return state->enabled;
}

// FUNCTION: 0x0044EE00
void ProtoAriesSecureDecrypt(ProtoAriesSecureState *state, unsigned char *data, int length)
{
    if (state->enabled != 0)
    {
        CryptArc4Apply(&state->recv, data, length);
        state->received = 1;
    }
}

// FUNCTION: 0x0044EE30
int ProtoAriesSecureVerify(ProtoAriesSecureState *state, unsigned char *data, int size)
{
    unsigned int contextWords[sizeof(CryptMD5) / sizeof(unsigned int)];
    CryptMD5 &context = *(CryptMD5 *)contextWords;
    int digest[4];
    if (!state->enabled || !state->received)
        return 0;
    if (size < 8)
        return -1;
    CryptMD5Init(&context);
    CryptMD5Update(&context, data, size - 8);
    CryptMD5Final(&context, digest, 16);
    return memcmp(data + size - 8, digest, 8) ? -2 : 0;
}

// FUNCTION: 0x0044EF40
int ProtoAriesSecureStrip(ProtoAriesSecureState *packet, int length)
{
    if (packet->enabled != 0)
    {
        if (packet->received != 0)
        {
            if (length >= 8)
                length = length - 8;
        }
    }
    return length;
}

// FUNCTION: 0x0044EF70
int ProtoAriesSecureGrow(ProtoAriesSecureState *secure, int length)
{
    if (secure->enabled != 0)
    {
        length += 8;
    }
    return length;
}

// FUNCTION: 0x0044EF90
int ProtoAriesSecureSign(ProtoAriesSecureState *secure, const unsigned char *message, int capacity)
{
    unsigned int contextWords[sizeof(CryptMD5) / sizeof(unsigned int)];
    CryptMD5 &context = *(CryptMD5 *)contextWords;
    int length = capacity - 8;
    if (secure->enabled != 0)
    {
        if (length < 0)
            return -1;
        CryptMD5Init(&context);
        CryptMD5Update(&context, message, length);
        CryptMD5Final(&context, (char *)message + length, 8);
    }
    return 0;
}

// FUNCTION: 0x0044EFF0
void ProtoAriesSecureEncrypt(ProtoAriesSecureState *state, unsigned char *data, int length)
{
    if (state->enabled != 0)
        CryptArc4Apply(&state->send, data, length);
}
} // namespace DirtySDK
