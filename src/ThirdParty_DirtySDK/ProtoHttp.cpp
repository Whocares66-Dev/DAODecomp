#include <intrin.h>

// From src/ThirdParty_DirtySDK/0x00447330_DirtySDK_ProtoHttpDestroy.cpp
namespace DirtySDK
{
void ProtoSSLDestroy(void* ssl);
void ProtoHttpDestroy(int state);
}
namespace FESL
{
void Free(void* ptr, unsigned tag, unsigned size);
}
namespace DirtySDK
{
// FUNCTION: 0x00447330
void ProtoHttpDestroy(int param_1)
{
    int ssl = *(int*)param_1;
    if (ssl != 0) {
        ProtoSSLDestroy((void*)ssl);
    }
    int recv = *(int*)(param_1 + 0x34);
    if (recv != 0) {
        FESL::Free((void*)recv, 0x70687470, *(unsigned*)(param_1 + 0xc));
    }
    FESL::Free((void*)param_1, 0x70687470, *(unsigned*)(param_1 + 0xc));
}
}

// From src/ThirdParty_DirtySDK/0x004473F0_DirtySDK_ProtoHttpSend.cpp
namespace DirtySDK
{
struct ProtoHttpRef {
    void* ssl;
    char pad04[0x14];
    int state;
    char pad1c[8];
    int postSize;
    char pad28[0x10];
    int limit;
    char pad3c[0x1c];
    unsigned timeout;
    unsigned deadline;
};
int ProtoHttpAppendChunk(const char*, int);
int ProtoSSLSend(void*, const char*, int);
unsigned NetTick();
// FUNCTION: 0x004473F0
int ProtoHttpSend(ProtoHttpRef* ref, const char* data, int size)
{
    if (ref->postSize >= 0 || ref->state != 2) {
        if (ref->state < 3)
            return 0;
        if (ref->state != 3)
            return -1;
    }
    if (size > ref->limit)
        size = ref->limit;
    if (ref->postSize < 0)
        return ProtoHttpAppendChunk(data, size);
    int result = ProtoSSLSend(ref->ssl, data, size);
    if (result > 0)
        ref->deadline = NetTick() + ref->timeout;
    else if (result < 0)
        ref->state = 7;
    return result;
}
}

// From src/ThirdParty_DirtySDK/0x00447470_DirtySDK_ProtoHttpAbort.cpp
namespace DirtySDK
{
int ProtoSSLStat(int, unsigned int, int, int);
void ProtoSSLDisconnect(int);
void ProtoHttpResetRequest();

struct ProtoHttp {
    int ssl;
    char pad4[0xd67];
    bool connected;
};

// FUNCTION: 0x00447470
void ProtoHttpAbort(ProtoHttp* http)
{
    int status = ProtoSSLStat(http->ssl, 0x73746174, 0, 0);
    if (status >= 0) {
        ProtoSSLDisconnect(http->ssl);
        http->connected = false;
    }
    ProtoHttpResetRequest();
    _ReadWriteBarrier();
}
}

// From src/ThirdParty_DirtySDK/0x00447730_DirtySDK_ProtoHttpUrlEncodeIntParm.cpp
namespace DirtySDK
{
int ds_snzprintf(char*, int, const char*, ...);
// FUNCTION: 0x00447730
int ProtoHttpUrlEncodeIntParm(char* dst, int size, const char* name, int value)
{
    int storage[8];
    char* buf = (char*)storage;
    ds_snzprintf(buf, 32, "%d", value);
    const char* p = buf;
    --size;
    while (*dst && size > 0) {
        ++dst;
        const char* p = buf;
        --size;
    }
    while (*name && size > 0) {
        *dst++ = *name++;
        const char* p = buf;
        --size;
    }
    while (*p && size > 0) {
        *dst++ = *p++;
        const char* p = buf;
        --size;
    }
    *dst = 0;
    return 0;
}
}

// From src/ThirdParty_DirtySDK/0x004477C0_DirtySDK_ProtoHttpUrlEncodeStrParm.cpp
// The first 256 entries classify input bytes. The hex digits follow them.
extern const char DAT_00BF1EA8[];

namespace DirtySDK
{

// FUNCTION: 0x004477C0
int ProtoHttpUrlEncodeStrParm(char* dst, int size, const char* prefix, const char* value)
{
    --size;
    while (*dst && size > 0) {
        ++dst;
        --size;
    }
    while (*prefix && size > 0) {
        *dst++ = *prefix++;
        --size;
    }

    while (*value && size > 2) {
        char raw = *value++;
        if (DAT_00BF1EA8[(unsigned char)raw] == '0') {
            unsigned int ch = raw & 0xff;
            *dst++ = '%';
            *dst++ = DAT_00BF1EA8[256 + (ch >> 4)];
            *dst++ = DAT_00BF1EA8[256 + (ch & 0x0f)];
            size -= 3;
        } else {
            *dst++ = raw;
            --size;
        }
    }

    while (*value && size > 0 && DAT_00BF1EA8[(unsigned char)*value] != '0') {
        *dst++ = *value++;
        --size;
    }
    *dst = '\0';
    return 0;
}

} // namespace DirtySDK
