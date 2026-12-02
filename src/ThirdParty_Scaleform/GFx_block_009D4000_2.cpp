#include <windows.h>
#include "GFxLog.h"
#include <math.h>
#include "GFxStream.h"

struct FUN_00977FE0_Context
{
    void FUN_00977FE0(float, float, float, float, float *);
};
struct Rect
{
    float x1, y1, x2, y2;
    FUN_00977FE0_Context context;
    char pad[20];
};
struct FUN_009D4D50_Context
{
    char pad[0x168];
    Rect *rects;
    unsigned count;
    void FUN_009D42A0(float *, float *);
    void FUN_009D4D50();
};
// Transforms three rectangle corners and updates each nonempty rectangle.

struct PointPageTable
{
    char unk0[0x14];
    char **pages;
};
struct PointRun
{
    PointPageTable *table;
    unsigned count, start;
    int unkC, unk10, unk14;
};
struct Entry
{
    float x, y, z, w;
    char rest[24];
};
struct Runs
{
    char pad[0x1c];
    unsigned count;
    char pad20[8];
    PointRun **pages;
};
struct BoundsArray
{
    Entry *entries;
    unsigned count;
    void FUN_009D5070(unsigned);
};
void FUN_009D5D20(PointRun *, float *, float *, float *, float *);
struct ScaleformState
{
    char pad[0x168];
    BoundsArray bounds;
    void FUN_009D5140(Runs *, Entry *, unsigned);
};

// Updates bounds for the two indexed entries of each point run.

struct ScaleformValue
{
    float value;
    float squaredQuarter;
    void FUN_009D5810(float value);
};

// Stores the input and its squared quarter-scale.

struct Point
{
    float x, y;
};
struct PointArray
{
    char pad0[8];
    unsigned count;
    char padC[8];
    Point **pages;
};
// Computes bounds over the stored points.

struct FUN_009D5940
{
    int unk00[2];
    unsigned count;
    int unk0C[2];
    float **pages;
    void update(float scaleX, float scaleY, float offsetX, float offsetY);
};

struct FUN_009E5F10
{
    unsigned count, capacity, unk08;
    unsigned char **blocks;
    void Add(const unsigned *value);
};
struct FUN_009D5FB0
{
    char pad0[8];
    unsigned unk08;
    char pad0C[16];
    FUN_009E5F10 unk1C;
    int unk2C;
    unsigned char *unk30;
    int unk34, unk38;
    void Run(int a, int b, unsigned c);
};
// Appends a six-word record and updates the nonnegative index range.

struct Pair
{
    float x, y;
};
struct ArrayData
{
    unsigned count, capacity, unk8;
    Pair **pages;
    void FUN_00947070(unsigned);
};
struct SourceArray
{
    int pad[5];
    Pair **pages;
};
struct Source
{
    SourceArray *array;
    unsigned count, index;
};
// Copies the current source pair into the destination array and advances both
// counts.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Item;
struct ItemV
{
    void *pad0[37];
    int(__thiscall *type)(Item *);
    void *pad98[36];
    int(__thiscall *get128)(Item *);
    int(__thiscall *get12c)(Item *);
    int(__thiscall *get130)(Item *);
    void *pad134;
    void(__thiscall *set138)(Item *, int);
    void(__thiscall *set13c)(Item *, const void *, int, int, int);
    bool(__thiscall *get140)(Item *);
    void(__thiscall *call144)(Item *);
    void(__thiscall *call148)(Item *);
    void *pad14c;
    void(__thiscall *call150)(Item *, wchar_t *, int);
    void(__thiscall *call154)(Item *, wchar_t *, int);
    void(__thiscall *call158)(Item *, int);
    void *pad15c[2];
    void(__thiscall *call164)(Item *, int);
};
struct RefV
{
    void(__thiscall *add)(Item *);
    void(__fastcall *release)(Item *, int);
};
struct Item
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual int type();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual int get128();
    virtual int get12c();
    virtual int get130();
    virtual void vf134();
    virtual void set138(int);
    virtual void set13c(const void *, int, int, int);
    virtual bool get140();
    virtual void call144();
    virtual void call148();
    virtual void vf14C();
    virtual void call150(wchar_t *, int);
    virtual void call154(wchar_t *, int);
    virtual void call158(int);
    virtual void vf15C();
    virtual void vf160();
    virtual void call164(int);
    int unk4;
    RefV *ref;
    char padC[8];
    char unk14[1];
};
struct Logger
{
    void *pad[3];
    GFxLog *(__thiscall *get)(Logger *, int);
};
class GFxMovieRoot
{
  public:
    char pad0[16];
    Logger *logger;
    char pad14[0xadc];
    void *(__stdcall *getContext)(void *);
    int(__stdcall *releaseContext)(void *, void *);
    char padAF8[4];
    int(__stdcall *composition)(void *, int, void *, int);
    char padB00[12];
    int available;
    int error;
    Item **FUN_009AE9F0(Item **);
    int HandleKoreanIME(void *);
};
struct Event
{
    int pad[2];
    int kind;
    unsigned msg;
    int wparam;
    int lparam;
    void *hwnd;
};
extern const int DAT_00ADEF14;
Item **__fastcall FUN_00966F30(GFxMovieRoot *, void *, Item **);
// Handles Korean IME composition messages.

typedef void(__fastcall *ReleaseFn)(void *, int);
struct RefVTable
{
    void *unk0;
    ReleaseFn unk4;
};
struct RefObject
{
    int unk0;
    int unk4;
    RefVTable *unk8;
};
struct RefFields
{
    RefObject *unk0;
    int unk4;
    RefObject *unk8;
    RefObject *unkC;
    RefObject *unk10;
    RefObject *unk14;
    RefObject *unk18;
};
// Releases the six referenced objects in reverse member order.

struct Tiny12
{
    unsigned char b[4];
    unsigned short s[2];
    unsigned int d;
    Tiny12 &operator=(const Tiny12 &o);
};

static __forceinline unsigned char StreamByte(GFxStream *stream)
{
    return stream->ReadU8();
}
static __forceinline unsigned short StreamWord(GFxStream *stream)
{
    return stream->ReadU16();
}
static __forceinline unsigned StreamDword(GFxStream *stream)
{
    return stream->ReadU32();
}

static __forceinline float ReadFixed(GFxStream *stream)
{
    return (float)((int)StreamDword(stream) * (1.0 / 65536.0));
}

void FUN_00910540(GFxStream *pin, const char *fmt, ...);

struct FilterData
{
    unsigned char flags;
    unsigned char blurX;
    unsigned char blurY;
    unsigned char strength;
    short angle;
    short distance;
    unsigned int color;

    FilterData &operator=(const FilterData &o);
};

static __forceinline unsigned char ReadFixed16As44(GFxStream *pin)
{
    unsigned int v = StreamDword(pin);
    unsigned int hi = v >> 16;
    if (hi > 15)
        hi = 15;
    return (unsigned char)(((v >> 12) & 0xf) | (hi << 4));
}

static __forceinline unsigned char ReadFixed8As44(GFxStream *pin)
{
    unsigned short v = StreamWord(pin);
    unsigned int hi = v >> 8;
    if (hi > 15)
        hi = 15;
    return (unsigned char)(((v >> 4) & 0xf) | (hi << 4));
}

static __forceinline unsigned char ReadFilterFlags(GFxStream *pin)
{
    unsigned char b = StreamByte(pin);
    unsigned char f = 0;
    if (b & 0x40)
        f |= 0x20;
    if (!(b & 0x20))
        f |= 0x40;
    if ((b & 0x0f) > 1)
        f |= 0x80;
    return f;
}

// Reads SWF filter records from a stream into an array of up to 4 filter
// descriptors.

__forceinline unsigned Skip(unsigned x)
{
    unsigned char b;
    b = x;
    if (b & 1)
        return 2;
    return 1;
}
struct PageTable
{
    int pad[3];
    unsigned char **pages;
};
struct PagedByteReader
{
    PageTable *table;
    unsigned Read(unsigned, int *);
    __declspec(noalias) unsigned FUN_0095DEE0(unsigned, unsigned *);
    unsigned FUN_0095E230(unsigned, void *);
};
struct Decoder
{
    PageTable *table;
    int decode(unsigned, unsigned *);
};
// Skips the encoded records and returns the resulting byte offset.

// From src/ThirdParty_Scaleform/0x009D4D50_FUN_009D4D50.cpp
// FUNCTION: 0x009D4D50
void FUN_009D4D50_Context::FUN_009D4D50()
{
    for (unsigned i = 0; i < count; ++i)
    {
        Rect *r = &rects[i];
        if (r->x1 < r->x2 && r->y1 < r->y2)
        {
            struct Points
            {
                float x1, y1, x2, y2, x3, y3;
            } points;
            points.x1 = r->x1;
            points.y1 = r->y1;
            points.x2 = r->x2;
            points.y2 = r->y1;
            points.x3 = r->x2;
            points.y3 = r->y2;
            FUN_009D42A0(&points.x1, &points.y1);
            FUN_009D42A0(&points.x2, &points.y2);
            FUN_009D42A0(&points.x3, &points.y3);
            r->context.FUN_00977FE0(r->x1, r->y1, r->x2, r->y2, &points.x1);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D5140_FUN_009D5140.cpp
// FUNCTION: 0x009D5140
void ScaleformState::FUN_009D5140(Runs *runs, Entry *volatile flags, unsigned n)
{
    for (unsigned i = 0; i < runs->count; ++i)
    {
        PointRun *run = &runs->pages[i >> 6][i & 63];
        if (run->unkC >= 0)
        {
            Entry *e = &flags[run->unkC];
            if (*(unsigned char *)e & 0x50)
            {
                if (!bounds.count)
                {
                    bounds.FUN_009D5070(n);
                }
                e = &bounds.entries[run->unkC];
                FUN_009D5D20(run, &e->x, &e->y, &e->z, &e->w);
            }
        }
        if (run->unk10 >= 0)
        {
            Entry *e = &flags[run->unk10];
            if (*(unsigned char *)e & 0x50)
            {
                if (!bounds.count)
                {
                    bounds.FUN_009D5070(n);
                }
                e = &bounds.entries[run->unk10];
                FUN_009D5D20(run, &e->x, &e->y, &e->z, &e->w);
            }
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D5810_FUN_009D5810.cpp
// FUNCTION: 0x009D5810
void ScaleformValue::FUN_009D5810(float value)
{
    this->value = value;
    float scaled = value * 0.25;
    this->squaredQuarter = scaled * scaled;
}

// From src/ThirdParty_Scaleform/0x009D5860_FUN_009D5860.cpp
// FUNCTION: 0x009D5860
void __fastcall FUN_009D5860(PointArray *self, void *, float *minX, float *minY, float *maxX, float *maxY)
{
    *minX = 1.0f;
    *minY = 1.0f;
    *maxX = 0.0f;
    *maxY = 0.0f;
    if (self->count)
    {
        float x = self->pages[0][0].x;
        *maxX = x;
        *minX = x;
        float y = self->pages[0][0].y;
        *maxY = y;
        *minY = y;
        for (unsigned i = 1; i < self->count; ++i)
        {
            Point *p = &self->pages[i >> 8][i & 255];
            if (p->x < *minX)
                *minX = p->x;
            if (p->y < *minY)
                *minY = p->y;
            if (p->x > *maxX)
                *maxX = p->x;
            if (p->y > *maxY)
                *maxY = p->y;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D5FB0_FUN_009D5FB0.cpp
// FUNCTION: 0x009D5FB0
void FUN_009D5FB0::Run(int a, int b, unsigned c)
{
    int first = a;
    unsigned record[6];
    record[0] = (unsigned)this;
    record[1] = 0;
    record[2] = unk08;
    record[3] = first;
    record[4] = b;
    record[5] = c;
    FUN_009E5F10 *list = &unk1C;
    list->Add(record);
    unsigned index = list->count - 1;
    unk30 = list->blocks[index >> 6] + (index & 63) * 24;
    if (first >= 0)
    {
        if (first < unk34)
            unk34 = first;
        if (first > unk38)
            unk38 = first;
    }
    if (b >= 0)
    {
        if (b < unk34)
            unk34 = b;
        if (b > unk38)
            unk38 = b;
    }
}

// From src/ThirdParty_Scaleform/0x009D60D0_FUN_009D60D0.cpp
// FUNCTION: 0x009D60D0
void __fastcall FUN_009D60D0(int *self)
{
    Source *source = (Source *)self[12];
    if (source && source->count > 1)
    {
        Pair value;
        value.x = source->array->pages[source->index >> 8][source->index & 255].x;
        value.y = source->array->pages[source->index >> 8][source->index & 255].y;
        ArrayData *dest = (ArrayData *)(self + 2);
        unsigned page = dest->count >> 8;
        if (page >= dest->capacity)
            dest->FUN_00947070(page);
        dest->pages[page][dest->count & 255] = value;
        ++dest->count;
        ++((Source *)self[12])->count;
    }
}

// From src/ThirdParty_Scaleform/0x009D64C0_FUN_009D64C0.cpp
// FUNCTION: 0x009D64C0
int GFxMovieRoot::HandleKoreanIME(void *p)
{
    Event *e = (Event *)p;
    Item *__restrict item;
    union {
        Item *out;
        unsigned flags;
        struct
        {
            wchar_t first, second;
        } text;
    } local;
    wchar_t buf[20];
    if (!available)
    {
        int err = error;
        if (err)
        {
            GFxLog *log = logger->get((Logger *)&logger, 4);
            if (log)
            {
                log->Release();
                log->LogError("Error: IMM32.DLL is not available, error code = 0x%X\n", err);
            }
            error = 0;
        }
        return 0;
    }
    if (e->kind == 1)
        goto unhandled;
    void *hwnd = e->hwnd;
    if (((unsigned)GetKeyboardLayout(0) & 0xffff) != 0x412)
        return 0;
    switch (e->msg)
    {
    case 0x10e:
        FUN_009AE9F0(&local.out);
        if (!local.out)
            goto done;
        item = local.out;
        if (!item)
            goto done;
        _ReadWriteBarrier();
        if (item->type() != 4)
            goto releaseOne;
        {
            item->ref->add(item);
            if (item->get140())
            {
                item->set138(0);
                item->call148();
            }
        }
        goto releaseTwo;
    case 0x10d:
        FUN_009AE9F0(&local.out);
        if (!local.out)
            goto done;
        item = local.out;
        if (!item)
            goto done;
        _ReadWriteBarrier();
        if (item->type() != 4)
            goto releaseOne;
        {
            item->ref->add(item);
            if (item->get140())
            {
                item->set13c(&DAT_00ADEF14, item->get12c(), item->get130(), -1);
                item->call144();
            }
        }
        goto releaseTwo;
    case 0x10f:
        FUN_009AE9F0(&local.out);
        if (!local.out)
            goto done;
        item = local.out;
        if (!item)
            goto done;
        _ReadWriteBarrier();
        if (item->type() != 4)
            goto releaseOne;
        {
            item->ref->add(item);
            if (item->get140())
            {
                int wp = e->wparam;
                local.flags = e->lparam;
                if (local.flags & 0x800)
                {
                    void *ctx = getContext ? getContext(hwnd) : 0;
                    unsigned len = composition ? composition(ctx, 0x800, 0, 0) : 0;
                    int r = composition ? composition(ctx, 0x800, buf, len) : 0;
                    if (r != -1 && r != -2)
                    {
                        buf[len / 2] = 0;
                        item->set138(0);
                    }
                    if (releaseContext)
                        releaseContext(hwnd, ctx);
                    item->call150(buf, -1);
                }
                if ((local.flags & 0x2000) && (local.flags & 0x4000))
                {
                    local.text.first = (wchar_t)wp;
                    local.text.second = 0;
                    item->set138(1);
                    int v = item->get128();
                    item->call158(v);
                    item->call154(&local.text.first, 1);
                    item->call164(0);
                }
            }
        }
        goto releaseTwo;
    case 0x286:
        goto done;
    default:
        goto unhandled;
    }
releaseTwo:
    item->ref->release(item, 0);
releaseOne:
    item->ref->release(item, 0);
done:
    return 2;
unhandled:
    return 0;
}

// From src/ThirdParty_Scaleform/0x009D6830_FUN_009D6830.cpp
// FUNCTION: 0x009D6830
void __fastcall FUN_009D6830(RefFields *p)
{
    {
        RefObject *q = p->unk18;
        if (q)
            q->unk8->unk4(q, 0);
    }
    {
        RefObject *q = p->unk14;
        if (q)
            q->unk8->unk4(q, 0);
    }
    {
        RefObject *q = p->unk10;
        if (q)
            q->unk8->unk4(q, 0);
    }
    {
        RefObject *q = p->unkC;
        if (q)
            q->unk8->unk4(q, 0);
    }
    {
        RefObject *q = p->unk8;
        if (q)
            q->unk8->unk4(q, 0);
    }
    {
        RefObject *q = p->unk0;
        if (q)
            q->unk8->unk4(q, 0);
    }
}

// From src/ThirdParty_Scaleform/0x009D6AB0_FUN_009D6AB0.cpp
// FUNCTION: 0x009D6AB0
Tiny12 &Tiny12::operator=(const Tiny12 &o)
{
    b[0] = o.b[0];
    b[1] = o.b[1];
    b[2] = o.b[2];
    b[3] = o.b[3];
    s[0] = o.s[0];
    s[1] = o.s[1];
    d = o.d;
    return *this;
}

// From src/ThirdParty_Scaleform/0x009D6AF0_FUN_009D6AF0.cpp
// FUNCTION: 0x009D6AF0
unsigned int FUN_009D6AF0(GFxStream *pin, FilterData *pfilters)
{
    unsigned char numFilters = StreamByte(pin);
    FUN_00910540(pin, "  filter count: %d\n", numFilters);
    unsigned int count = 0;

    if (numFilters)
    {
        FilterData *pcur = pfilters;
        while (numFilters--)
        {
            unsigned int code = StreamByte(pin);
            FilterData filter;
            filter.blurY = 0;
            filter.blurX = 0;
            filter.strength = 0x10;
            filter.angle = 0;
            filter.distance = 0;
            filter.color = 0;
            filter.flags = (unsigned char)code;

            unsigned int skip = 0;
            switch (code)
            {
            case 0: // DropShadow
                pin->ReadRgba((GColor *)&filter.color);
                filter.blurX = ReadFixed16As44(pin);
                filter.blurY = ReadFixed16As44(pin);
                {
                    float angle = (float)((double)ReadFixed(pin) * 1800.0 / 3.1415927410125732);
                    filter.angle = (short)fmod((double)angle, 3600.0);
                    float dist = ReadFixed(pin);
                    filter.distance = (short)((double)dist * 20.0);
                }
                filter.strength = ReadFixed8As44(pin);
                filter.flags |= ReadFilterFlags(pin);
                if (pfilters && count < 4)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case 1: // Blur
                filter.blurX = ReadFixed16As44(pin);
                filter.blurY = ReadFixed16As44(pin);
                {
                    unsigned char b = StreamByte(pin);
                    filter.flags |= ((b & 0xf8) > 8) ? 0x80 : 0;
                }
                if (pfilters && count < 4)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case 2: // Glow
                pin->ReadRgba((GColor *)&filter.color);
                filter.blurX = ReadFixed16As44(pin);
                filter.blurY = ReadFixed16As44(pin);
                filter.strength = ReadFixed8As44(pin);
                filter.flags |= ReadFilterFlags(pin);
                if (pfilters && count < 4)
                {
                    count++;
                    *pcur++ = filter;
                }
                break;
            case 3: // Bevel
                skip = 27;
                break;
            case 4: // GradientGlow
                skip = StreamByte(pin) * 5 + 19;
                break;
            case 5: // Convolution
            {
                unsigned int mx = StreamByte(pin);
                unsigned int my = StreamByte(pin);
                skip = mx * my * 4 + 13;
            }
            break;
            case 6: // ColorMatrix
                skip = 80;
                break;
            case 7: // GradientBevel
                skip = StreamByte(pin) * 5 + 19;
                break;
            default:
                FUN_00910540(pin, "Unknown filter code %d\n", code);
                break;
            }
            while (skip--)
                StreamByte(pin);
        }
    }
    return count;
}

// From src/ThirdParty_Scaleform/0x009D75A0_FUN_009D75A0.cpp
// FUNCTION: 0x009D75A0
unsigned __fastcall FUN_009D75A0(char *self, void *, unsigned pos)
{
    PagedByteReader *reader = (PagedByteReader *)(self + 0x14);
    unsigned count, value;
    char buffer[12];
    pos += reader->Read(pos, (int *)&count);
    pos += reader->Read(pos, (int *)&count);
    pos += reader->Read(pos, (int *)&count);
    pos += reader->Read(pos, (int *)&count);
    pos += ((Decoder *)reader)->decode(pos, &count);
    if (count)
    {
        unsigned char **pages = reader->table->pages;
        do
        {
            --count;
            pos += Skip(pages[pos >> 12][pos & 0xfff]);
            pos += Skip(pages[pos >> 12][pos & 0xfff]);
            pos += reader->FUN_0095DEE0(pos, &value);
            if (!(value & 1))
            {
                value >>= 1;
                while (value--)
                    pos += reader->FUN_0095E230(pos, buffer);
            }
        } while (count);
    }
    return pos;
}
