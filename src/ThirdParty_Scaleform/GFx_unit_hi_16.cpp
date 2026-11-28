#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct Ref
{
    unsigned *p;
    Ref(const Ref &r) : p(r.p)
    {
        InterlockedExchangeAdd((LONG *)(p + 2), 1);
    }
};
struct Handle
{
    int unk0;
    unsigned *unk4;
    unsigned unk8;
    Handle *FUN_009A90C0(int, Ref);
};
struct Entry
{
    int unk0;
    int unk4;
    int unk8;
    int value;
    int unk10;
};
struct Data
{
    int unk0;
    unsigned unk4;
    int unk8;
    Entry entries[1];
};
static struct
{
    Data *data;
    int FUN_009AA900(const Handle &, unsigned);
    // Looks up a value using a hashed reference.
    // From src/ThirdParty_Scaleform/0x009ABC60_FUN_009ABC60.cpp
    // FUNCTION: 0x009ABC60
    int FUN_009ABC60(int value, const Ref &ref)
    {
        Handle h;
        Handle *key = h.FUN_009A90C0(value, ref);
        int *result;
        if (data)
        {
            unsigned hash = data->unk4 & key->unk8;
            int index = FUN_009AA900(*key, hash);
            if (index >= 0)
            {
                Entry *e = &data->entries[index];
                if (e)
                {
                    result = &e->value;
                    goto done;
                }
            }
        }
        result = 0;
    done:
        unsigned *p = h.unk4;
        if (InterlockedExchangeAdd((LONG *)(p + 2), -1) - 1 == 0)
            GMemory::Free(p);
        return result ? *result : 0;
    }

} table;

int invoke(int value, const Ref &ref)
{
    return table.FUN_009ABC60(value, ref);
}

struct RefObj
{
    char pad[0x294];
    char unk294;
};
struct ContextOwner
{
    RefObj *p;
    bool FUN_0092A6D0(RefObj **, const char *);
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
typedef Value GASValue;
struct Rect
{
    float x1, y1, x2, y2;
};
struct GASObject
{
    bool FUN_009C7860(char *, RefObj **, Value *);
};
struct GASStageCtorFunction : GASObject
{
    bool FUN_009BD890(char *, RefObj **, Value *);
};

void *__fastcall FUN_00930D10(char *);

GASValue *__cdecl FUN_009BD810(GASValue *, char *, float *);
// Retrieves the stage rectangle properties or delegates to the base object.
// From src/ThirdParty_Scaleform/0x009BD890_FUN_009BD890.cpp
// FUNCTION: 0x009BD890
bool GASStageCtorFunction::FUN_009BD890(char *context, RefObj **name, Value *out)
{
    union {
        Rect r;
        GASValue v;
    };
    union {
        Rect tmp;
        GASValue v2;
    };
    ContextOwner *owner = (ContextOwner *)(context + 0x78);
    if (owner->p->unk294 == 1)
    {
        if (owner->FUN_0092A6D0(name, "visibleRect"))
        {
            void *root = FUN_00930D10(context);
            (*(Rect * (__thiscall ***)(void *, Rect *)) root)[26](root, &tmp);
            out->FUN_00983480(FUN_009BD810(&v, context, (float *)&tmp));
            if (v.type >= 5)
                v.FUN_00983360();
            return true;
        }

        if (owner->FUN_0092A6D0(name, "safeRect"))
        {
            void *root = FUN_00930D10(context);
            (*(Rect * (__thiscall ***)(void *, Rect *)) root)[27](root, &r);
            if (r.x1 >= r.x2 || r.y1 >= r.y2)
            {
                void *root = FUN_00930D10(context);
                Rect *p = (*(Rect * (__thiscall ***)(void *, Rect *)) root)[26](root, &tmp);
                float a = p->x1, b = p->y1, c = p->x2, d = p->y2;
                r.x1 = a;
                r.y1 = b;
                r.x2 = c;
                r.y2 = d;
            }
            out->FUN_00983480(FUN_009BD810(&v2, context, (float *)&r));
            if (v2.type >= 5)
                v2.FUN_00983360();
            return true;
        }
        if (owner->FUN_0092A6D0(name, "originalRect"))
        {
            void *root = FUN_00930D10(context);
            void *obj = (*(void *(__thiscall ***)(void *))root)[1](root);
            (*(Rect * (__thiscall ***)(void *, Rect *)) obj)[9](obj, &r);
            out->FUN_00983480(FUN_009BD810(&v2, context, (float *)&r));
            if (v2.type >= 5)
                v2.FUN_00983360();
            return true;
        }
        goto fallback;
    }
fallback:
    return FUN_009C7860(context, name, out);
}

struct Point
{
    float x, y;
};
struct ArrayData
{
    unsigned size, capacity, unk8;
    Point **pages;
    void FUN_00947070(unsigned);
};
struct Context
{
    char pad[4];
    int count;
};
struct Object
{
    char pad[8];
    ArrayData points;
    char pad18[0x18];
    Context *context;
    void FUN_009D6150(float, float, float, float, float, float);
};
__forceinline void append(ArrayData *a, Point p)
{
    unsigned page = *(volatile unsigned *)&a->size >> 8;
    if (page >= a->capacity)
        a->FUN_00947070(page);
    a->pages[page][a->size & 255] = p;
    ++a->size;
}
__forceinline float magnitude(float v)
{
    return v < 0.0f ? -v : v;
}
// Subdivides or appends a point depending on its distance from the preceding
// segment.
// From src/ThirdParty_Scaleform/0x009D63C0_FUN_009D63C0.cpp
// FUNCTION: 0x009D63C0
void __fastcall FUN_009D63C0(Object *self, void *, float x1, float y1, float x2, float y2)
{
    ArrayData *a = &self->points;
    unsigned i = a->size - 1;
    Point *p = &a->pages[i >> 8][i & 255];
    float d = magnitude((y1 - p->y) * (x2 - x1) - (y2 - y1) * (x1 - p->x));
    if (d < 9.999999747378752e-05)
    {
        Point q = {x2, y2};
        append(a, q);
        ++self->context->count;
    }
    else
    {
        self->FUN_009D6150(p->x, p->y, x1, y1, x2, y2);
    }
}
