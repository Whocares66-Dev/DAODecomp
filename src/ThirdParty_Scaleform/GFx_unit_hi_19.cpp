#include <new.h>
#include <intrin.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Input;
struct GASObject;
struct RefTarget
{
    void(__thiscall *addref)(GASObject *);
    void(__fastcall *release)(GASObject *, int);
};
struct GASObject
{
    int unk0;
    int unk4;
    RefTarget *unk8;
    int unkC;
};

struct GASValueEx : GASValue
{
    void FUN_00984200(GASObject *);
};
struct GASStyleSheetObject : GASObject
{
    char pad10[0x24];
    GASStyleSheetObject(Input *) throw();
};
struct Args
{
    int unk0;
    GASValueEx *value;
    GASObjectInterface *object;
    int pad[3];
    Input *input;
};
// Assigns an existing stylesheet object or creates one for the value.
// From src/ThirdParty_Scaleform/0x009AE1D0_FUN_009AE1D0.cpp
// FUNCTION: 0x009AE1D0
void FUN_009AE1D0(Args *args)
{
    GASObject *object;
    if (args->object && ((int(__thiscall *)(GASObjectInterface *))(*(void ***)args->object)[2])(args->object) == 0x1f &&
        !((bool(__thiscall *)(GASObjectInterface *))(*(void ***)args->object)[18])(args->object))
    {
        if (args->object)
        {
            object = (GASObject *)((char *)args->object - 0x10);
            if (object)
                object->unk8->addref(object);
        }
        else
        {
            object = 0;
            _ReadWriteBarrier();
        }
    }
    else
    {
        void *p = GMemory::Alloc(0x34);
        GASStyleSheetObject *sheet;
        if (p)
        {
            ((GASObject *)p)->unk4 = 0x56471e89;
            ((GASObject *)p)->unk8 = (RefTarget *)0x9fe1234a;
            sheet = new (p) GASStyleSheetObject(args->input);
        }
        else
        {
            sheet = 0;
        }
        _ReadWriteBarrier();
        object = sheet;
    }
    args->value->FUN_00984200(object);
    if (object)
        object->unk8->release(object, 0);
}

namespace GMemory
{
void __stdcall Free(void *);
}
typedef struct
{
    unsigned char type;
    void FUN_00983360();
} Value;
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    void Resize(unsigned);
};
typedef struct
{
    char pad[0x34];
    GArrayDataBase<Value *> array;
    void FUN_009B67F0(int);
} Object;
// Resizes an array of values, releasing removed entries and clearing new
// entries.
// From src/ThirdParty_Scaleform/0x009B67F0_FUN_009B67F0.cpp
// FUNCTION: 0x009B67F0
void Object::FUN_009B67F0(int n)
{
    if (n < 0)
        n = 0;
    unsigned old = array.size;
    for (unsigned i = n; i < old; ++i)
    {
        Value *p = array.data[i];
        if (p)
        {
            if (p->type >= 5)
                p->FUN_00983360();
            GMemory::Free(p);
        }
    }
    array.Resize(n);
    for (unsigned i = old; i < (unsigned)n; ++i)
        array.data[i] = 0;
}

#include <new>
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
struct GASArrayObject
{
    GASArrayObject(int) throw();
};
struct GASArrayCtorFunction
{
    GASArrayObject *vfunction13(int value);
};
// From src/ThirdParty_Scaleform/0x009B8F80_FUN_009B8F80.cpp
// FUNCTION: 0x009B8F80
GASArrayObject *GASArrayCtorFunction::vfunction13(int value)
{
    GASArrayObject *p = (GASArrayObject *)GMemory::Alloc(0x48);
    if (p)
    {
        *(unsigned int *)((char *)p + 4) = 0x56471e89;
        *(unsigned int *)((char *)p + 8) = 0x9fe1234a;
        return new (p) GASArrayObject(value);
    }
    return 0;
}

#include <new>
struct GASBooleanObject
{
    int pad0;
    int unk04;
    int unk08;
    GASBooleanObject(int arg) throw();
};
struct GASBooleanCtorFunction
{
    GASBooleanObject *vfunction13(int arg);
};
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
// From src/ThirdParty_Scaleform/0x009B9800_FUN_009B9800.cpp
// FUNCTION: 0x009B9800
GASBooleanObject *GASBooleanCtorFunction::vfunction13(int arg)
{
    GASBooleanObject *p = (GASBooleanObject *)GMemory::Alloc(0x34);
    if (p != 0)
    {
        p->unk04 = 0x56471e89;
        p->unk08 = 0x9fe1234a;
        return new (p) GASBooleanObject(arg);
    }
    return 0;
}

#include <math.h>
__forceinline float Extremum(float start, float control, float end)
{
    float denominator = 2.0f * control - start - end;
    return denominator == 0.0f ? -1.0f : (control - start) / denominator;
}

struct Point
{
    short x, y;
};
struct Contour
{
    unsigned start, count;
};
void FUN_009444F0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float *x, float *y);

struct GFxContourBounds
{
    char pad[0x2c];
    Point **points;
    char pad30[4];
    unsigned count;
    char pad38[8];
    Contour **contours;

    void FUN_009D7140(int *minx, int *miny, int *maxx, int *maxy);
};

// Calculates the bounds of the indexed quadratic contours.
// From src/ThirdParty_Scaleform/0x009D7140_FUN_009D7140.cpp
// FUNCTION: 0x009D7140
void GFxContourBounds::FUN_009D7140(int *minx, int *miny, int *maxx, int *maxy)
{
    *minx = 0x3fff;
    *miny = 0x3fff;
    *maxx = -0x3fff;
    *maxy = -0x3fff;
    for (unsigned i = 0; i < count; ++i)
    {
        Contour *c = &contours[i >> 6][i & 63];
        Point p = points[c->start >> 6][c->start & 63];
        p.x >>= 1;
        int y = p.y;
        int x = p.x;
        if (x < *minx)
            *minx = x;
        if (y < *miny)
            *miny = y;
        if (x > *maxx)
            *maxx = x;
        if (y > *maxy)
            *maxy = y;
        for (unsigned j = 1; j < c->count; ++j)
        {
            unsigned idx = c->start + j;
            Point *q = &points[idx >> 6][idx & 63];
            if (q->x & 1)
            {
                idx = c->start + (++j);
                Point *r = &points[idx >> 6][idx & 63];
                int x2 = r->x >> 1;
                float t = Extremum((double)(float)x, (double)(float)(q->x >> 1), x2);
                float ox, oy;
                if (t > 0.0f && t < 1.0f)
                {
                    FUN_009444F0((float)x, (float)y, (float)(q->x >> 1), (float)q->y, (float)(r->x >> 1), (float)r->y,
                                 t, &ox, &oy);
                    int iy = (int)((float)floor(oy) + 0.5);
                    int ix = (int)((float)floor(ox) + 0.5);
                    if (ix < *minx)
                        *minx = ix;
                    if (iy < *miny)
                        *miny = iy;
                    if (ix > *maxx)
                        *maxx = ix;
                    if (iy > *maxy)
                        *maxy = iy;
                }
                int y2 = r->y;
                t = Extremum((double)(float)y, (double)(float)q->y, y2);
                if (t > 0.0f && t < 1.0f)
                {
                    FUN_009444F0((float)x, (float)y, (float)(q->x >> 1), (float)q->y, (float)(r->x >> 1), (float)r->y,
                                 t, &ox, &oy);
                    int iy = (int)((float)floor(oy) + 0.5);
                    int ix = (int)((float)floor(ox) + 0.5);
                    if (ix < *minx)
                        *minx = ix;
                    if (iy < *miny)
                        *miny = iy;
                    if (ix > *maxx)
                        *maxx = ix;
                    if (iy > *maxy)
                        *maxy = iy;
                }
                p = *r;
            }
            else
            {
                p = *q;
            }
            p.x >>= 1;
            y = p.y;
            x = p.x;
            if (x < *minx)
                *minx = x;
            if (y < *miny)
                *miny = y;
            if (x > *maxx)
                *maxx = x;
            if (y > *maxy)
                *maxy = y;
        }
    }
}

struct Node
{
    int pad0[2];
    int value;
    int padC[2];
    int count;
};
struct Key
{
    Node *node;
};
struct Item
{
    virtual void f0();
    virtual void f1();
    virtual Key *f2();
};
struct Entry
{
    int unk0;
    Item *item;
};
struct Collection
{
    Entry *entries;
    int count;
};
struct Arg
{
    int unk0;
    unsigned char type;
};
void __fastcall FUN_009808A0(int *self);
// Finds an item whose key matches the supplied key.
// From src/ThirdParty_Scaleform/0x009DACB0_FUN_009DACB0.cpp
// FUNCTION: 0x009DACB0
Item *__fastcall FUN_009DACB0(Collection *self, void *, Arg *arg, Key *key)
{
    if (!key->node->count)
        return 0;
    Item *result = 0;
    int count = self->count;
    if (arg->type > 6)
    {
        for (int i = 0; i < count; ++i)
        {
            Item *item = self->entries[i].item;
            if (item && item->f2()->node == key->node)
            {
                result = item;
                break;
            }
        }
    }
    else
    {
        if (!key->node->value)
            FUN_009808A0((int *)key->node);
        for (int i = 0; i < count; ++i)
        {
            Item *item = self->entries[i].item;
            if (item)
            {
                Key *other = item->f2();
                if (!other->node->value)
                    FUN_009808A0((int *)other->node);
                if (((Node *volatile &)key->node)->value == other->node->value)
                {
                    result = item;
                    break;
                }
            }
        }
    }
    return result;
}
