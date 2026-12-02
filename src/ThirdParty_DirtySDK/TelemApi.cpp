// TOOLCHAIN: rtm
#include "DirtySDK/TelemApi.h"
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/ProtoAries.h"
#include "DirtySDK/TagField.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/Util.h"
#include <string.h>
#include <stddef.h>

namespace DirtySDK
{
struct TelemFilter
{
    int type;
    unsigned int module;
    unsigned int group;
};

struct TelemCallback
{
    void (*func)(TelemApiRef *, void *);
    void *userData;
};

struct TelemRecord
{
    unsigned int module;
    unsigned int group;
    unsigned int time;
    unsigned int text[4];
};

struct TelemApiRef
{
    ProtoAriesRef *proto;
    int memGroup;
    char authText[128];
    unsigned addr;
    int port;
    int active;
    int drainPending;
    char locale[4];
    char countryList[0x400];
    int countryListed;
    int unblock;
    int identPending;
    void (*identCallback)(TelemApiRef *, void *, int);
    void *identUser;
    unsigned startTime;
    unsigned lastFlush;
    char *formatBuf;
    int formatBufSize;
    char *sendBuf;
    int sendBufSize;
    char region;
    char anonymous;
    char pad4CA[2];
    unsigned numFilters;
    TelemFilter filters[32];
    TelemCallback callbacks[3];
    int userData;
    unsigned capacity;
    unsigned head;
    unsigned tail;
    unsigned flags;
    unsigned threshold;
    int time;
    TelemRecord *records;
};
} // namespace DirtySDK

namespace DirtySDK
{
}

namespace DirtySDK
{
// FUNCTION: 0x00444F90
static void TelemApiCallCallback(TelemApiRef *ref, int index)
{
    if (ref->callbacks[index].func != 0)
    {
        ref->callbacks[index].func(ref, ref->callbacks[index].userData);
    }
}

// FUNCTION: 0x00444FB0
int __fastcall TelemApiEventCount(TelemApiRef *events)
{
    if (events == 0)
    {
        return 0;
    }
    unsigned flags = *(unsigned *)((char *)events + 0x678);
    if ((flags & 1) != 0)
    {
        return 0;
    }
    if ((flags & 2) != 0)
    {
        return *(int *)((char *)events + 0x66c);
    }
    unsigned tail = *(unsigned *)((char *)events + 0x674);
    unsigned head = *(unsigned *)((char *)events + 0x670);
    if (tail >= head)
    {
        return (tail - head) + 1;
    }
    return (*(int *)((char *)events + 0x66c) - head) + 1 + tail;
}

// FUNCTION: 0x00444FF0
static int TelemApiFilterAllows(TelemApiRef *ref, unsigned int module, unsigned int group)
{
    int allowed = 1;
    for (unsigned int i = 0; i < ref->numFilters; ++i)
    {
        if ((ref->filters[i].module == 0x2a2a2a2a || ref->filters[i].module == module) &&
            (ref->filters[i].group == 0x2a2a2a2a || ref->filters[i].group == group))
        {
            allowed = ref->filters[i].type;
        }
    }
    return allowed == 1;
}

// FUNCTION: 0x00445050
static void TelemApiSend(TelemApiRef *ref, int type)
{
    if (ProtoAriesStatus(ref->proto, 'stat', 0, 0) != 3)
    {
        TagFieldSetString(ref->sendBuf, ref->sendBufSize, "AUTH", ref->authText);
        ProtoAriesConnect(ref->proto, 0, ref->addr, ref->port);
    }
    ProtoAriesSend(ref->proto, type, 0, ref->sendBuf, -1);
}

// FUNCTION: 0x004450C0
void TelemApiCheckCountryList(TelemApiRef *api)
{
    char country[3];
    const char *locale = api->locale;
    const char *entry = api->countryList;
    const unsigned length = strlen(locale);
    if (length)
    {
        for (; entry && *entry; entry += 3)
        {
            TagFieldGetString((unsigned char *)entry, (unsigned char *)country, sizeof(country), (unsigned char *)"");
            if (ds_strnicmp(locale, country, 2) == 0)
            {
                api->countryListed = 1;
                return;
            }
        }
        api->countryListed = 0;
    }
    else
    {
        api->countryListed = length;
    }
}

// FUNCTION: 0x00445140
int __fastcall TelemApiIsEnabled(TelemApiRef *param)
{
    unsigned char *bytes = (unsigned char *)param;
    if ((bytes[0x678] & 4) != 0 || *(int *)((char *)param + 0x49c) == 1 || *(int *)((char *)param + 0x4a0) == 1)
        return 0;
    return 1;
}

// FUNCTION: 0x00445170
TelemApiRef *TelemApiCreate(int ringSize, int userData)
{
    const int n = 0x400;
    int memGroup = DirtyMemGroupQuery();
    if (ringSize == 0)
        ringSize = 0x40;
    unsigned size = ringSize * 0x1c + 0xe88;
    TelemApiRef *t = (TelemApiRef *)FESL::Alloc(size, 0x74656c6d, memGroup);
    if (t)
    {
        memset(t, 0, size);
        char *p = (char *)t + 0x688;
        t->formatBuf = p;
        p += n;
        t->sendBuf = p;
        p += n;
        p += 0;
        t->records = (TelemRecord *)p;
        t->capacity = ringSize;
        unsigned th = (unsigned)(ringSize * 0x4b) / 100;
        t->userData = userData;
        t->memGroup = memGroup;
        t->formatBufSize = n;
        t->sendBufSize = n;
        t->flags = 5;
        t->time = 15000;
        t->threshold = th;
    }
    return t;
}

// FUNCTION: 0x00445230
int TelemApiAuthorize(TelemApiRef *ref, const char *grant)
{
    ref->addr = TagFieldGetAddress((unsigned char *)grant, 0);
    const char *p = strchr(grant, ',');
    if (!p)
        return 0x6d697373;
    const char *next = p + 1;
    ref->port = TagFieldGetNumber(next, 0);
    p = strchr(next, ',');
    if (!p)
        return 0x6d697373;
    TagFieldGetString((unsigned char *)p + 3, (unsigned char *)ref->locale, 4, (unsigned char *)"");
    char *end = strchr(ref->locale, ',');
    if (end)
        *end = 0;
    TelemApiCheckCountryList(ref);
    p = strchr(p + 1, ',');
    if (!p)
        return 0x6d697373;
    TagFieldGetString((unsigned char *)p + 1, (unsigned char *)ref->authText, 128, (unsigned char *)"");
    ref->startTime = NetTick();
    return 0;
}

// FUNCTION: 0x004452F0
int TelemApiStart(TelemApiRef *api)
{
    DirtyMemGroupEnter(api->memGroup);
    api->proto = ProtoAriesCreate(0x2000);
    DirtyMemGroupLeave();
    if (api->proto == 0)
        return 0;
    api->active = 1;
    return 1;
}

// FUNCTION: 0x00445330
int TelemApiStatus(TelemApiRef *s, int selector, char *out, int size)
{
    if (!s)
        return -1;
    switch (selector)
    {
    case 'ctry':
        return s->countryListed == 0;
    case 'evth':
        return s->head;
    case 'evtt':
        return s->tail;
    case 'full':
        return (s->flags >> 1) & 1;
    case 'halt':
        return (s->flags >> 2) & 1;
    case 'locl':
        if (out && s->locale[0])
        {
            ds_strnzcpy(out, s->locale, size);
            return 0;
        }
        return -1;
    case 'maxe':
        return s->capacity;
    case 'mflt':
        return 32;
    case 'mpty':
        return s->flags & 1;
    case 'nabl':
        return TelemApiIsEnabled(s);
    case 'nflt':
        return s->numFilters;
    case 'nume':
        return TelemApiEventCount(s);
    case 'ssiz':
        return s->capacity * 28 + 12;
    case 'time':
        return s->time;
    default:
        return -1;
    }
}

// FUNCTION: 0x00445460
int TelemApiControl(TelemApiRef *api, int selector, int value, const char *text)
{
    int result = 0;
    if (!api)
        return 0;
    switch (selector)
    {
    case 'auth':
        api->anonymous = (char)value;
        break;
    case 'cdbl':
        if (text)
        {
            strncpy(api->countryList, text, 0x400);
            TelemApiCheckCountryList(api);
        }
        break;
    case 'halt':
        if (!value)
            api->flags &= ~4;
        else
            api->flags |= 4;
        break;
    case 'logc':
        if (!value)
            api->region = 0;
        else if ((char)value == '+' || (char)value == '-' || (char)value == '~' || (char)value == '=' ||
                 ((char)value >= '0' && (char)value <= '9') || ((char)value >= 'A' && (char)value <= 'Z') ||
                 ((char)value >= 'a' && (char)value <= 'z'))
            api->region = (char)value;
        else
            result = -1;
        break;
    case 'thrs':
        if ((unsigned)value <= 100)
            api->threshold = api->capacity * (unsigned)value / 100;
        if (!api->threshold)
            api->threshold = 1;
        break;
    case 'time':
        if (value >= 0)
            api->time = value;
        break;
    case 'unbl':
        api->unblock = value <= 0;
        break;
    }
    return result;
}

// FUNCTION: 0x004455C0
TelemRecord *TelemApiRingPop(TelemApiRef *ring, TelemRecord *out)
{
    if (!ring)
        return 0;
    if (ring->flags & 1)
        return 0;
    ring->flags &= ~2;
    TelemRecord *entry = &ring->records[ring->head];
    if (out)
        *out = *entry;
    if (ring->tail == ring->head)
    {
        *(volatile unsigned *)&ring->flags |= 1;
        if (ring->callbacks[1].func)
            ring->callbacks[1].func(ring, ring->callbacks[1].userData);
    }
    else
    {
        ++ring->head;
        if (ring->head == ring->capacity)
            ring->head = 0;
    }
    return out;
}

// FUNCTION: 0x00445660
int TelemApiRingPush(TelemApiRef *ref, const TelemRecord *event)
{
    if (!ref || !event)
        return -1;

    unsigned flags = ref->flags;
    if (flags & 2)
    {
        if (ref->userData == 0)
            return -2;
        if (++ref->head == ref->capacity)
            ref->head = 0;
    }

    TelemRecord *dest;
    if (flags & 1)
    {
        dest = ref->records;
        ref->tail = 0;
        ref->head = 0;
        ref->flags = flags & ~1U;
    }
    else
    {
        if (++ref->tail == ref->capacity)
            ref->tail = 0;
        dest = ref->records + ref->tail;
    }
    *dest = *event;
    ref->drainPending = 1;
    if ((ref->tail + 1) % ref->capacity == ref->head)
    {
        ref->flags |= 2;
        TelemCallback *cb = &ref->callbacks[0];
        if (cb->func)
            cb->func(ref, cb->userData);
    }
    return 0;
}

// FUNCTION: 0x00445760
static void TelemApiFlushEvents(TelemApiRef *ref)
{
    if (ref != 0 && (ref->authText[0] != 0 || ref->anonymous != 0))
    {
        unsigned int now = NetTick();
        if (TelemApiEventCount(ref) == 0)
        {
            ref->lastFlush = now;
            return;
        }
        if (ref->addr != 0 && ref->port != 0 && ref->active != 0 && ref->proto != 0)
        {
            char *out = ref->formatBuf;
            TelemRecord rec;
            for (unsigned int i = 0; i < 0x15; ++i)
            {
                unsigned int baseSec = ref->startTime / 1000;
                NetTick();
                if (TelemApiRingPop(ref, &rec) == 0)
                {
                    break;
                }
                rec.time -= baseSec;
                const char *text = strlen((char *)rec.text) == 0 ? "-" : (char *)rec.text;
                int regionChar = ref->region == 0 ? 0x2d : (int)ref->region;
                out += ds_snzprintf(out, 0x26, "%08X/%c/%c%c%c%c/%c%c%c%c/%s", rec.time, regionChar,
                                    (char)(rec.module >> 24), (char)(rec.module >> 16), (char)(rec.module >> 8),
                                    (char)rec.module, (char)(rec.group >> 24), (char)(rec.group >> 16),
                                    (char)(rec.group >> 8), (char)rec.group, text);
                *out++ = ',';
            }
            out[-1] = 0;
            ref->sendBuf[0] = 0;
            TagFieldSetString(ref->sendBuf, ref->sendBufSize, "STR", ref->formatBuf);
            TelemApiSend(ref, '&lgr');
            ref->lastFlush = now;
        }
    }
}

// FUNCTION: 0x00445900
void __cdecl TelemApiUpdate(TelemApiRef *ref)
{
    if (ref->active == 0 || ref->proto == 0)
    {
        return;
    }
    ProtoAriesUpdate(ref->proto);
    unsigned int type;
    unsigned int subtype;
    const char *payload;
    for (;;)
    {
        int iLen = (ref->proto != 0) ? ProtoAriesPeek(ref->proto, &type, &subtype, &payload) : -1;
        if (iLen < 0)
        {
            break;
        }
        ProtoAriesRecv(ref->proto, 0, 0, 0, 0);
        switch (type)
        {
        case 0x26626567: {
            int ident =
                TagFieldGetNumber((const char *)TagFieldFind((unsigned char *)payload, (unsigned char *)"IDENT"), -1);
            if (ref->identPending != 0 && ref->identCallback != 0)
            {
                ref->identPending = 0;
                ref->identCallback(ref, ref->identUser, ident);
            }
            break;
        }
        case 0x266c6772: {
            if (TelemApiEventCount(ref) != 0)
            {
                TelemApiFlushEvents(ref);
            }
            break;
        }
        }
    }
    if (ref->drainPending != 0 && TelemApiEventCount(ref) == 0 && ProtoAriesStatus(ref->proto, 0x6f627566, 0, 0) == 0)
    {
        ref->drainPending = 0;
        TelemApiCallCallback(ref, 2);
    }
    if ((ref->flags & 4) == 0 && ref->countryListed != 1 && ref->unblock != 1)
    {
        unsigned int now = NetTick();
        if ((unsigned int)TelemApiEventCount(ref) >= ref->threshold || now - ref->lastFlush > ref->time)
        {
            TelemApiFlushEvents(ref);
        }
    }
}

#define IS_ALNUM(c) (((c) >= '0' && (c) <= '9') || ((c) >= 'A' && (c) <= 'Z') || ((c) >= 'a' && (c) <= 'z'))
#define IS_VALID_TAG(t)                                                                                                \
    (IS_ALNUM((char)((t) >> 24)) && IS_ALNUM((char)((t) >> 16)) && IS_ALNUM((char)((t) >> 8)) && IS_ALNUM((char)(t)))

// FUNCTION: 0x00445A70
void __cdecl TelemApiEvent(TelemApiRef *ref, int type, int value, const char *text)
{
    if (ref != 0 && IS_VALID_TAG((unsigned int)type) && IS_VALID_TAG((unsigned int)value) &&
        TelemApiFilterAllows(ref, (unsigned int)type, (unsigned int)value) == 1)
    {

        TelemRecord record;
        memset(&record, 0, sizeof(record));

        if (text != 0)
        {
            char *dst = (char *)record.text;
            for (unsigned int i = 0; i < 15; ++i)
            {
                char c = *text++;
                if (c == '\0')
                {
                    break;
                }
                if (!(IS_ALNUM(c) || c == '.' || c == '/' || c == '+' || c == '-' || c == '=' || c == '_' || c == '~'))
                {
                    c = '_';
                }
                dst[i] = c;
            }
        }

        record.module = (unsigned int)type;
        record.group = (unsigned int)value;
        record.time = NetTick() / 1000;
        TelemApiRingPush(ref, &record);
    }
}

// FUNCTION: 0x00445C70
void TelemApiStop(TelemApiRef *ref)
{
    ref->lastFlush = 0;
    TelemApiUpdate(ref);
    ref->active = 0;
    if (ref->proto != 0)
    {
        ProtoAriesClose(ref->proto);
        ProtoAriesDestroy(ref->proto);
        ref->proto = 0;
    }
}

// FUNCTION: 0x00445CC0
void TelemApiDestroy(TelemApiRef *ref)
{
    if (ref->proto != 0)
    {
        ref->lastFlush = 0;
        TelemApiUpdate(ref);
        ref->active = 0;
        if (ref->proto != 0)
        {
            ProtoAriesClose(ref->proto);
            ProtoAriesDestroy(ref->proto);
            ref->proto = 0;
        }
    }
    FESL::Free(ref, 0x74656c6d, ref->memGroup);
}
} // namespace DirtySDK
