#include <string.h>

// From src/ThirdParty_DirtySDK/0x00446090_DirtySDK_ProtoAriesCreate.cpp
namespace FESL
{
void* Alloc(unsigned int, int, int);
}
namespace DirtySDK
{
int DirtyMemGroupQuery();
struct ProtoAriesRef {
    int unk0, unk4;
    char pad8[0x58];
    int unk60;
    char pad64[4];
    int unk68;
    char pad6c[8];
    int unk74;
    char* unk78;
    char pad7c[8];
    char* unk84;
    char pad88[0xe];
    short unk96;
    char pad98[0x260];
    char unk2f8[4];
};
// FUNCTION: 0x00446090
ProtoAriesRef* ProtoAriesCreate(int size)
{
    int group = DirtyMemGroupQuery();
    ProtoAriesRef* ref = (ProtoAriesRef*)FESL::Alloc(size * 2 + 0x2fc, 0x70617269, group);
    if (!ref)
        return 0;
    memset(ref, 0, 0x2fc);
    ref->unk68 = size;
    ref->unk84 = ref->unk2f8;
    ref->unk74 = size;
    ref->unk4 = group;
    ref->unk78 = ref->unk2f8 + size;
    ref->unk0 = 0;
    ref->unk60 = 0;
    ref->unk96 = 0;
    return ref;
}
}

// From src/ThirdParty_DirtySDK/0x00446110_DirtySDK_ProtoAriesDestroy.cpp
namespace FESL
{
void Free(void* ptr, unsigned int tag, unsigned int size);
}
namespace DirtySDK
{
void ProtoSSLDestroy(void* proto);
// FUNCTION: 0x00446110
void ProtoAriesDestroy(void** state)
{
    if (*state != 0) {
        ProtoSSLDestroy(*state);
    }
    FESL::Free(state, 0x70617269, (unsigned int)state[1]);
}
}

// From src/ThirdParty_DirtySDK/0x00446260_DirtySDK_ProtoAriesSecure.cpp
namespace DirtySDK
{
struct ProtoAries {
    int pad[0x94 / 4];
    unsigned short secure;
};

// FUNCTION: 0x00446260
void ProtoAriesSecure(ProtoAries* proto, int value)
{
    proto->secure = value == 1;
}
}

// From src/ThirdParty_DirtySDK/0x0044ED70_DirtySDK_ProtoAriesGetSecureState.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044ED70
int ProtoAriesGetSecureState(const unsigned int* key, unsigned int* keyOut, unsigned int* ticketOut)
{
    if (keyOut)
        memcpy(keyOut, key, 0x20);
    if (ticketOut)
        memcpy(ticketOut, key + 8, 0x34);
    return 1;
}
}

// From src/ThirdParty_DirtySDK/0x0044EDB0_DirtySDK_ProtoAriesSecureInit.cpp
namespace DirtySDK
{
void CryptArc4Init(void* state, const unsigned char* key, int length, int drop);
// FUNCTION: 0x0044EDB0
int ProtoAriesSecureInit(unsigned int* state, const unsigned char* key)
{
    *state = 0;
    if (key) {
        *state = 1;
        state[1] = 0;
        CryptArc4Init((char*)state + 0x10a, key, 0x10, -1);
        CryptArc4Init(state + 2, key + 0x10, 0x10, -1);
    }
    return *state;
}
}

// From src/ThirdParty_DirtySDK/0x0044EE00_DirtySDK_ProtoAriesSecureDecrypt.cpp
namespace DirtySDK
{
struct ProtoAriesSecureState {
    int unk0;
    int unk4;
    int state[256];
};
void CryptArc4Apply(int* state, void* data, int length);
// FUNCTION: 0x0044EE00
void ProtoAriesSecureDecrypt(ProtoAriesSecureState* state, void* data, int length)
{
    if (state->unk0 != 0) {
        CryptArc4Apply(state->state, data, length);
        state->unk4 = 1;
    }
}
}

// From src/ThirdParty_DirtySDK/0x0044EE30_DirtySDK_ProtoAriesSecureVerify.cpp
struct CryptMD5T {
    int data[23];
};
namespace DirtySDK
{
void CryptMD5Init(CryptMD5T*);
void CryptMD5Update(CryptMD5T*, const void*, int);
void CryptMD5Final(CryptMD5T*, void*, int);
// FUNCTION: 0x0044EE30
int ProtoAriesSecureVerify(int* state, unsigned char* data, int size)
{
    CryptMD5T context;
    int digest[4];
    if (!state[0] || !state[1])
        return 0;
    if (size < 8)
        return -1;
    CryptMD5Init(&context);
    CryptMD5Update(&context, data, size - 8);
    CryptMD5Final(&context, digest, 16);
    return memcmp(data + size - 8, digest, 8) ? -2 : 0;
}
}

// From src/ThirdParty_DirtySDK/0x0044EF40_DirtySDK_ProtoAriesSecureStrip.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044EF40
int ProtoAriesSecureStrip(int* packet, int length)
{
    if (*packet != 0) {
        if (packet[1] != 0) {
            if (length >= 8)
                length = length - 8;
        }
    }
    return length;
}
}

// From src/ThirdParty_DirtySDK/0x0044EF70_DirtySDK_ProtoAriesSecureGrow.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044EF70
int ProtoAriesSecureGrow(int* secure, int length)
{
    if (*secure != 0) {
        length += 8;
    }
    return length;
}
}

// From src/ThirdParty_DirtySDK/0x0044EF90_DirtySDK_ProtoAriesSecureSign.cpp
namespace DirtySDK
{
struct CryptMD5T {
    int pad[0x48 / 4];
    unsigned count;
    unsigned state[4];
};
void CryptMD5Init(CryptMD5T* context);
void CryptMD5Update(CryptMD5T* context, const void* data, int length);
void CryptMD5Final(CryptMD5T* context, void* digest, int length);

// FUNCTION: 0x0044EF90
int ProtoAriesSecureSign(int* secure, const void* message, int capacity)
{
    CryptMD5T context;
    int length = capacity - 8;
    if (*secure != 0) {
        if (length < 0)
            return -1;
        CryptMD5Init(&context);
        CryptMD5Update(&context, message, length);
        CryptMD5Final(&context, (char*)message + length, 8);
    }
    return 0;
}
}

// From src/ThirdParty_DirtySDK/0x0044EFF0_DirtySDK_ProtoAriesSecureEncrypt.cpp
namespace DirtySDK
{
void CryptArc4Apply(void*);
// FUNCTION: 0x0044EFF0
void ProtoAriesSecureEncrypt(int* p)
{
    if (*p != 0)
        CryptArc4Apply((char*)p + 0x10a);
}
}
