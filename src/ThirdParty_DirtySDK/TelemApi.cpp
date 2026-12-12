// TOOLCHAIN: rtm
#include "DirtySDK/TelemApiState.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/ProtoAries.h"
#include "DirtySDK/TagField.h"
#include "DirtySDK/Util.h"
#include "Fesl/FeslAlloc.h"
#include <string.h>

namespace DirtySDK
{
// FUNCTION: 0x00444F90
static void TelemApiCallCallback(TelemApiRef *ref, int index)
{
    if (ref->callbacks[index].func)
        ref->callbacks[index].func(ref, ref->callbacks[index].userData);
}

// FUNCTION: 0x00444FB0
int __fastcall TelemApiEventCount(TelemApiRef *events)
{
    if (!events)
        return 0;
    unsigned flags = events->flags;
    if (flags & TelemApiRef::Empty)
        return 0;
    if (flags & TelemApiRef::Full)
        return events->capacity;
    unsigned tail = events->tail;
    unsigned head = events->head;
    if (tail >= head)
        return tail - head + 1;
    return events->capacity - head + 1 + tail;
}

// FUNCTION: 0x00444FF0
static int TelemApiFilterAllows(TelemApiRef *ref, unsigned int module, unsigned int group)
{
    // The last matching filter controls the event.
    int allowed = 1;
    for (unsigned int i = 0; i < ref->numFilters; ++i)
    {
        const TelemFilter &filter = ref->filters[i];
        if ((filter.module == '****' || filter.module == module) && (filter.group == '****' || filter.group == group))
            allowed = filter.type;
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
    if (!length)
    {
        api->countryListed = 0;
        return;
    }
    for (; entry && *entry; entry += 3)
    {
        TagFieldGetString(entry, country, sizeof(country), "");
        if (ds_strnicmp(locale, country, 2) == 0)
        {
            api->countryListed = 1;
            return;
        }
    }
    api->countryListed = 0;
}

// FUNCTION: 0x00445140
int __fastcall TelemApiIsEnabled(TelemApiRef *param)
{
    if ((param->flags & TelemApiRef::Halted) != 0 || param->countryListed == 1 || param->unblock == 1)
        return 0;
    return 1;
}

// FUNCTION: 0x00445170
TelemApiRef *TelemApiCreate(int ringSize, int overwrite)
{
    const int bufferSize = 1024;
    int memGroup = DirtyMemGroupQuery();
    if (ringSize == 0)
        ringSize = 64;
    unsigned size = ringSize * sizeof(TelemRecord) + sizeof(TelemApiRef) + 2 * bufferSize;
    TelemApiRef *t = static_cast<TelemApiRef *>(FESL::Alloc(size, 'telm', memGroup));
    if (t)
    {
        memset(t, 0, size);
        char *p = reinterpret_cast<char *>(t + 1);
        t->formatBuf = p;
        p += bufferSize;
        t->sendBuf = p;
        p += bufferSize;
        t->records = reinterpret_cast<TelemRecord *>(p);
        t->capacity = ringSize;
        t->overwrite = overwrite;
        t->memGroup = memGroup;
        t->formatBufSize = bufferSize;
        t->sendBufSize = bufferSize;
        t->flags = TelemApiRef::Empty | TelemApiRef::Halted;
        t->flushInterval = 15000;
        t->threshold = t->capacity * 75u / 100;
    }
    return t;
}

// FUNCTION: 0x00445230
int TelemApiAuthorize(TelemApiRef *ref, const char *grant)
{
    ref->addr = TagFieldGetAddress(grant, 0);
    const char *p = strchr(grant, ',');
    if (!p)
        return 'miss';
    const char *next = p + 1;
    ref->port = TagFieldGetNumber(next, 0);
    p = strchr(next, ',');
    if (!p)
        return 'miss';
    TagFieldGetString(p + 3, ref->locale, sizeof(ref->locale), "");
    char *end = strchr(ref->locale, ',');
    if (end)
        *end = 0;
    TelemApiCheckCountryList(ref);
    p = strchr(p + 1, ',');
    if (!p)
        return 'miss';
    TagFieldGetString(p + 1, ref->authText, sizeof(ref->authText), "");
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
        return sizeof(s->filters) / sizeof(s->filters[0]);
    case 'mpty':
        return s->flags & TelemApiRef::Empty;
    case 'nabl':
        return TelemApiIsEnabled(s);
    case 'nflt':
        return s->numFilters;
    case 'nume':
        return TelemApiEventCount(s);
    case 'ssiz':
        return s->capacity * sizeof(TelemRecord) + 12;
    case 'time':
        return s->flushInterval;
    default:
        return -1;
    }
}

#define IS_ALNUM(c) (((c) >= '0' && (c) <= '9') || ((c) >= 'A' && (c) <= 'Z') || ((c) >= 'a' && (c) <= 'z'))

// FUNCTION: 0x00445460
int TelemApiControl(TelemApiRef *api, int selector, int value, const char *text)
{
    int result = 0;
    if (!api)
        return 0;
    switch (selector)
    {
    case 'auth':
        api->anonymous = static_cast<char>(value);
        break;
    case 'cdbl':
        if (text)
        {
            strncpy(api->countryList, text, sizeof(api->countryList));
            TelemApiCheckCountryList(api);
        }
        break;
    case 'halt':
        if (!value)
            api->flags &= ~TelemApiRef::Halted;
        else
            api->flags |= TelemApiRef::Halted;
        break;
    case 'logc': {
        char region = static_cast<char>(value);
        if (!value)
            api->region = 0;
        else if (region == '+' || region == '-' || region == '~' || region == '=' || IS_ALNUM(region))
            api->region = region;
        else
            result = -1;
        break;
    }
    case 'thrs':
        if (value >= 0 && value <= 100)
            api->threshold = api->capacity * value / 100;
        if (!api->threshold)
            api->threshold = 1;
        break;
    case 'time':
        if (value >= 0)
            api->flushInterval = value;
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
    if (ring->flags & TelemApiRef::Empty)
        return 0;
    ring->flags &= ~TelemApiRef::Full;
    TelemRecord *entry = &ring->records[ring->head];
    if (out)
        *out = *entry;
    if (ring->tail == ring->head)
    {
        ring->flags |= TelemApiRef::Empty;
        TelemCallback *cb = &ring->callbacks[1];
        if (cb->func)
            cb->func(ring, cb->userData);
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
    if (flags & TelemApiRef::Full)
    {
        if (ref->overwrite == 0)
            return -2;
        if (++ref->head == ref->capacity)
            ref->head = 0;
    }

    TelemRecord *dest;
    if (flags & TelemApiRef::Empty)
    {
        dest = ref->records;
        ref->tail = 0;
        ref->head = 0;
        ref->flags = flags & ~TelemApiRef::Empty;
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
        ref->flags |= TelemApiRef::Full;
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
            for (unsigned int i = 0; i < 21; ++i)
            {
                unsigned int baseSec = ref->startTime / 1000;
                NetTick();
                if (TelemApiRingPop(ref, &rec) == 0)
                {
                    break;
                }
                rec.time -= baseSec;
                const char *message = reinterpret_cast<const char *>(&rec.text);
                const char *text = strlen(message) == 0 ? "-" : message;
                int regionChar = ref->region == 0 ? '-' : static_cast<int>(ref->region);
                out += ds_snzprintf(out, 38, "%08X/%c/%c%c%c%c/%c%c%c%c/%s", rec.time, regionChar,
                                    static_cast<char>(rec.module >> 24), static_cast<char>(rec.module >> 16),
                                    static_cast<char>(rec.module >> 8), static_cast<char>(rec.module),
                                    static_cast<char>(rec.group >> 24), static_cast<char>(rec.group >> 16),
                                    static_cast<char>(rec.group >> 8), static_cast<char>(rec.group), text);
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
        case '&beg': {
            int ident = TagFieldGetNumber(TagFieldFind(payload, "IDENT"), -1);
            if (ref->identPending != 0 && ref->identCallback != 0)
            {
                ref->identPending = 0;
                ref->identCallback(ref, ref->identUser, ident);
            }
            break;
        }
        case '&lgr': {
            if (TelemApiEventCount(ref) != 0)
            {
                TelemApiFlushEvents(ref);
            }
            break;
        }
        }
    }
    if (ref->drainPending != 0 && TelemApiEventCount(ref) == 0 && ProtoAriesStatus(ref->proto, 'obuf', 0, 0) == 0)
    {
        ref->drainPending = 0;
        TelemApiCallCallback(ref, 2);
    }
    if ((ref->flags & TelemApiRef::Halted) == 0 && ref->countryListed != 1 && ref->unblock != 1)
    {
        unsigned int now = NetTick();
        if (TelemApiEventCount(ref) >= ref->threshold || now - ref->lastFlush > ref->flushInterval)
        {
            TelemApiFlushEvents(ref);
        }
    }
}

static __forceinline bool IsValidTag(unsigned tag)
{
    return IS_ALNUM(static_cast<char>(tag >> 24)) && IS_ALNUM(static_cast<char>(tag >> 16)) &&
           IS_ALNUM(static_cast<char>(tag >> 8)) && IS_ALNUM(static_cast<char>(tag));
}

// FUNCTION: 0x00445A70
void __cdecl TelemApiEvent(TelemApiRef *ref, int module, int group, const char *text)
{
    if (ref != 0 && IsValidTag(module) && IsValidTag(group) && TelemApiFilterAllows(ref, module, group) == 1)
    {
        TelemRecord record;
        memset(&record, 0, sizeof(record));

        if (text != 0)
        {
            char *dst = reinterpret_cast<char *>(&record.text);
            for (unsigned int i = 0; i < sizeof(record.text) - 1; ++i)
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

        record.module = module;
        record.group = group;
        record.time = NetTick() / 1000;
        TelemApiRingPush(ref, &record);
    }
}

#undef IS_ALNUM

// FUNCTION: 0x00445C70
__forceinline void TelemApiStop(TelemApiRef *ref)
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
    if (ref->proto)
        TelemApiStop(ref);
    FESL::Free(ref, 'telm', ref->memGroup);
}
} // namespace DirtySDK
