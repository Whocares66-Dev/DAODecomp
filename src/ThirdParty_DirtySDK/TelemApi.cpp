#include <string.h>
#include <stddef.h>

// From src/ThirdParty_DirtySDK/0x00444FB0_DirtySDK_TelemApiEventCount.cpp
namespace DirtySDK
{
// FUNCTION: 0x00444FB0
int __fastcall TelemApiEventCount(void* events)
{
    if (events == 0) {
        return 0;
    }
    unsigned flags = *(unsigned*)((char*)events + 0x678);
    if ((flags & 1) != 0) {
        return 0;
    }
    if ((flags & 2) != 0) {
        return *(int*)((char*)events + 0x66c);
    }
    unsigned tail = *(unsigned*)((char*)events + 0x674);
    unsigned head = *(unsigned*)((char*)events + 0x670);
    if (tail >= head) {
        return (tail - head) + 1;
    }
    return (*(int*)((char*)events + 0x66c) - head) + 1 + tail;
}
}

// From src/ThirdParty_DirtySDK/0x004450C0_DirtySDK_TelemApiCheckCountryList.cpp
namespace DirtySDK
{
struct TelemApiRef {
    char pad0[0x98];
    char locale[4];
    char countryList[0x400];
    int countryListed;
};

void TagFieldGetString(const char* src, char* dst, int size, const char* fallback);
int ds_strnicmp(const char* a, const char* b, unsigned int count);

// FUNCTION: 0x004450C0
void TelemApiCheckCountryList(TelemApiRef* api)
{
    char country[3];
    const char* locale = api->locale;
    const char* entry = api->countryList;
    const unsigned length = strlen(locale);
    if (length) {
        for (; entry && *entry; entry += 3) {
            TagFieldGetString(entry, country, sizeof(country), "");
            if (ds_strnicmp(locale, country, 2) == 0) {
                api->countryListed = 1;
                return;
            }
        }
        api->countryListed = 0;
    } else {
        api->countryListed = length;
    }
}
}

// From src/ThirdParty_DirtySDK/0x00445140_DirtySDK_TelemApiIsEnabled.cpp
namespace DirtySDK
{
// FUNCTION: 0x00445140
int __fastcall TelemApiIsEnabled(void* param)
{
    unsigned char* bytes = (unsigned char*)param;
    if ((bytes[0x678] & 4) != 0 || *(int*)((char*)param + 0x49c) == 1 || *(int*)((char*)param + 0x4a0) == 1)
        return 0;
    return 1;
}
}

// From src/ThirdParty_DirtySDK/0x00445170_DirtySDK_TelemApiCreate.cpp
namespace FESL
{
void* Alloc(unsigned size, int tag, int group);
}
namespace DirtySDK
{
int DirtyMemGroupQuery();

struct TelemApi {
    char pad0[4];
    int memGroup;
    char pad1[0x4b8 - 8];
    char* buf0;
    int size0;
    char* buf1;
    int size1;
    char pad2[0x668 - 0x4c8];
    int userData;
    int ringSize;
    char pad3[0x678 - 0x670];
    int unk678;
    int threshold;
    int timeout;
    char* ring;
};

// FUNCTION: 0x00445170
TelemApi* TelemApiCreate(int ringSize, int userData)
{
    const int n = 0x400;
    int memGroup = DirtyMemGroupQuery();
    if (ringSize == 0)
        ringSize = 0x40;
    unsigned size = ringSize * 0x1c + 0xe88;
    TelemApi* t = (TelemApi*)FESL::Alloc(size, 0x74656c6d, memGroup);
    if (t) {
        memset(t, 0, size);
        char* p = (char*)t + 0x688;
        t->buf0 = p;
        p += n;
        t->buf1 = p;
        p += n;
        p += 0;
        t->ring = p;
        t->ringSize = ringSize;
        unsigned th = (unsigned)(ringSize * 0x4b) / 100;
        t->userData = userData;
        t->memGroup = memGroup;
        t->size0 = n;
        t->size1 = n;
        t->unk678 = 5;
        t->timeout = 15000;
        t->threshold = th;
    }
    return t;
}
}

// From src/ThirdParty_DirtySDK/0x00445330_DirtySDK_TelemApiStatus.cpp
namespace DirtySDK
{
struct TelemState {
    char pad0[0x98];
    char locale[0x404];
    int country;
    char pad4a0[0x2c];
    int filter;
    char pad4d0[0x19c];
    int maxEvents;
    int head;
    int tail;
    unsigned flags;
    int unk67c;
    int time;
};
int __fastcall TelemApiEventCount(void*);
int __fastcall TelemApiIsEnabled(void*);
char* ds_strnzcpy(char*, const char*, size_t);
// FUNCTION: 0x00445330
int TelemApiStatus(TelemState* s, int selector, char* out, int size)
{
    if (!s)
        return -1;
    switch (selector) {
    case 'ctry':
        return s->country == 0;
    case 'evth':
        return s->head;
    case 'evtt':
        return s->tail;
    case 'full':
        return (s->flags >> 1) & 1;
    case 'halt':
        return (s->flags >> 2) & 1;
    case 'locl':
        if (out && s->locale[0]) {
            ds_strnzcpy(out, s->locale, size);
            return 0;
        }
        return -1;
    case 'maxe':
        return s->maxEvents;
    case 'mflt':
        return 32;
    case 'mpty':
        return s->flags & 1;
    case 'nabl':
        return TelemApiIsEnabled(s);
    case 'nflt':
        return s->filter;
    case 'nume':
        return TelemApiEventCount(s);
    case 'ssiz':
        return s->maxEvents * 28 + 12;
    case 'time':
        return s->time;
    default:
        return -1;
    }
}
}

// From src/ThirdParty_DirtySDK/0x004455C0_DirtySDK_TelemApiRingPop.cpp
namespace DirtySDK
{
struct Record {
    int data[7];
};
struct Ring {
    char pad[0x658];
    void (*callback)(Ring*, void*);
    void* context;
    char pad660[0xc];
    int capacity;
    int head;
    int tail;
    unsigned flags;
    char pad67c[8];
    Record* records;
};
// FUNCTION: 0x004455C0
Record* TelemApiRingPop(Ring* ring, Record* out)
{
    if (!ring)
        return 0;
    if (ring->flags & 1)
        return 0;
    ring->flags &= ~2;
    Record* entry = &ring->records[ring->head];
    if (out)
        *out = *entry;
    if (ring->tail == ring->head) {
        *(volatile unsigned*)&ring->flags |= 1;
        if (ring->callback)
            ring->callback(ring, ring->context);
    } else {
        ++ring->head;
        if (ring->head == ring->capacity)
            ring->head = 0;
    }
    return out;
}
}
