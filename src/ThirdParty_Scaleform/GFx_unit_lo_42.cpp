#include <math.h>
#include "GRefCountBaseImpl.h"
#include "gfx/GMemory.h"

template <class T> struct GPoint
{
    T x, y;
};

struct GRectFloat
{
    float x1, y1, x2, y2;
};

struct GMatrix2D
{
    float m00, m01, m02, m10, m11, m12;
    void TransformByInverse(GPoint<float> *out, const GPoint<float> &point) const;
};

struct GFxDisplayTransform
{
    int x, y;
    double sx, sy, rotation;
    GMatrix2D matrix;
};

GFxDisplayTransform *__fastcall FUN_0092A650(GFxDisplayTransform *);
double FUN_00920130(double);

struct GASStringNode
{
    const char *text;
    int unk4, unk8, refs;
    void FUN_009802B0();
};

struct Data
{
    unsigned length, capacity;
    int refs;
    char text[1];
};

struct RefPtr
{
    Data *p;
    void Release() throw();
    RefPtr *FUN_0090F2A0(const char *);
    void FUN_0090FD10(const char *, unsigned, unsigned);
};

RefPtr *__fastcall FUN_0090F280(RefPtr *);

struct Owner
{
    GASStringNode **FUN_0091FA50(GASStringNode **, RefPtr *);
    GASStringNode **FUN_0092A6A0(GASStringNode **, const char *);
};

struct GFxCharacter;
struct GFxASCharacter;

struct GFxMovieRoot
{
    int pad0[0x918 / 4];
    GPoint<float> mouse;
    GFxCharacter *GetTopMostEntity(const GPoint<float> &, bool, GFxCharacter *);
};

GFxMovieRoot *__fastcall FUN_00930D10(Owner *);
void FUN_00930AF0(const char *, unsigned, RefPtr *);
void __cdecl FUN_009333D0(Owner *, const char *, ...);
extern const char *DAT_00C19D48[];

struct GASValue
{
    unsigned char type;
    void FUN_00983360();
    void FUN_0091F9D0(double);
    void FUN_0091F9F0(unsigned char);
    void FUN_00983EA0(GFxASCharacter *);
    void FUN_0091F9A0(GASStringNode **);
};

struct Object
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual const char *v11();
};

struct GFxCharacter : GRefCountBaseImpl
{
    virtual void v1();
    virtual GASStringNode **v2();
    virtual unsigned char v3();
    virtual int v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(GRectFloat *, const GMatrix2D *);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual GFxCharacter *GetTopMostMouseEntity(const GPoint<float> &, bool, GFxCharacter *);

    int pad10[5];
    GFxASCharacter *parent;
};

struct GFxASCharacter : GFxCharacter
{
    virtual void v15();
    virtual GFxMovieRoot *v16();
    virtual void v17();
    virtual Object *v18();
    virtual void v19();
    virtual void v20();
    virtual GFxASCharacter *v21();
    virtual Owner *v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual unsigned v59();

    int pad28[6];
    float alpha;
    int unk44;
    GMatrix2D matrix;
    int pad60[8];
    int depth;
    int pad84[2];
    unsigned short flags;

    GFxDisplayTransform *FUN_0097BAB0(GFxDisplayTransform *);
    GMatrix2D *FUN_0092AB10(GMatrix2D *);
    bool GetStandardMember(int index, GASValue *out, bool warn);
};

__forceinline void ReleaseIntern(GASStringNode *node)
{
    if (--node->refs == 0)
        node->FUN_009802B0();
}

__forceinline void Lock(GFxCharacter *p)
{
    if (p)
        p->AddRef();
}

__forceinline void Unlock(GFxCharacter *p)
{
    if (p)
        p->Release();
}

__forceinline void ReplaceSlashes(RefPtr *file)
{
    unsigned i = 0;
    unsigned length = file->p->length & 0x7fffffff;
    for (; i < length; ++i)
    {
        if (file->p->text[i] == '\\')
            file->p->text[i] = '/';
    }
}

// Retrieves a standard ActionScript character property, including paths and
// local mouse coordinates.
// From src/ThirdParty_Scaleform/0x0097D1E0_FUN_0097D1E0.cpp
// FUNCTION: 0x0097D1E0
bool GFxASCharacter::GetStandardMember(int index, GASValue *out, bool warn)
{
    struct
    {
        GASStringNode *blendMode;
        GASStringNode *targetPath;
        GASStringNode *dropTarget;
        GASStringNode *url;
        GASStringNode *quality;
    } strings;
    struct
    {
        union {
            GPoint<float> point;
            GRectFloat bounds;
        };
        GMatrix2D inverseSource;
        GFxDisplayTransform transform;
    } geometry;

    if (warn && (index < 0 || index > 21))
    {
        FUN_009333D0(v22(), "Invalid GetProperty query, property number %d\n", index);
        return false;
    }
    if (index == -1 || index > 31 || !(v59() & (1u << index)))
        return false;

    switch (index)
    {
    case 0:
        FUN_0092A650(&geometry.transform);
        out->FUN_0091F9D0(FUN_00920130(FUN_0097BAB0(&geometry.transform)->x));
        return true;
    case 1:
        FUN_0092A650(&geometry.transform);
        out->FUN_0091F9D0(FUN_00920130(FUN_0097BAB0(&geometry.transform)->y));
        return true;
    case 2:
        FUN_0092A650(&geometry.transform);
        out->FUN_0091F9D0(FUN_0097BAB0(&geometry.transform)->sx);
        return true;
    case 3:
        FUN_0092A650(&geometry.transform);
        out->FUN_0091F9D0(FUN_0097BAB0(&geometry.transform)->sy);
        return true;
    case 8:
        v10(&geometry.bounds, &matrix);
        out->FUN_0091F9D0(FUN_00920130(floor((double)(float)(geometry.bounds.x2 - geometry.bounds.x1))));
        return true;
    case 9:
        v10(&geometry.bounds, &matrix);
        out->FUN_0091F9D0(FUN_00920130(floor((double)(float)(geometry.bounds.y2 - geometry.bounds.y1))));
        return true;
    case 10:
        FUN_0092A650(&geometry.transform);
        out->FUN_0091F9D0(FUN_0097BAB0(&geometry.transform)->rotation);
        return true;
    case 6:
        out->FUN_0091F9D0(alpha * 100.0);
        return true;
    case 7:
        out->FUN_0091F9F0(v3());
        return true;
    case 23:
        out->FUN_0091F9A0(v22()->FUN_0092A6A0(&strings.blendMode, DAT_00C19D48[v4()]));
        ReleaseIntern(strings.blendMode);
        return true;
    case 13:
        out->FUN_0091F9A0(v2());
        return true;
    case 26:
        out->FUN_0091F9F0((unsigned char)(flags >> 4) & 1);
        return true;
    case 27:
        out->FUN_0091F9F0((unsigned char)(flags >> 13) & 1);
        return true;
    case 11: {
        RefPtr path;
        FUN_0090F280(&path);
        GFxASCharacter *root = v21();
        Lock(root);
        GFxASCharacter *p = this;
        do
        {
            if (p == root)
                break;
            path.FUN_0090FD10((*p->v2())->text, 0, ~0u);
            path.FUN_0090FD10("/", 0, ~0u);
            p = p->parent;
        } while (p);
        out->FUN_0091F9A0(v22()->FUN_0091FA50(&strings.targetPath, &path));
        ReleaseIntern(strings.targetPath);
        Unlock(root);
        path.Release();
        return true;
    }
    case 22:
        if (parent)
        {
            out->FUN_00983EA0(parent);
        }
        else
        {
            out->FUN_00983360();
            out->type = 0;
        }
        return true;
    case 14: {
        float mouseY;
        RefPtr path;

        out->FUN_00983360();
        out->type = 0;
        GFxMovieRoot *movie = FUN_00930D10(v22());
        mouseY = movie->mouse.y;
        geometry.point.x = movie->mouse.x;
        geometry.point.y = mouseY;
        GFxCharacter *p = movie->GetTopMostEntity(geometry.point, true, this);
        FUN_0090F280(&path);
        GFxASCharacter *root = v21();
        Lock(root);
        for (; p && p != root; p = p->parent)
        {
            path.FUN_0090FD10((*p->v2())->text, 0, ~0u);
            path.FUN_0090FD10("/", 0, ~0u);
        }
        out->FUN_0091F9A0(v22()->FUN_0091FA50(&strings.dropTarget, &path));
        ReleaseIntern(strings.dropTarget);
        Unlock(root);
        path.Release();
        return true;
    }
    case 15: {
        RefPtr file;
        RefPtr path;
        file.FUN_0090F2A0(v18()->v11());
        FUN_0090F280(&path);
        ReplaceSlashes(&file);
        FUN_00930AF0(file.p->text, file.p->length & 0x7fffffff, &path);
        out->FUN_0091F9A0(v22()->FUN_0091FA50(&strings.url, &path));
        ReleaseIntern(strings.url);
        path.Release();
        file.Release();
        return true;
    }
    case 16:
        out->FUN_0091F9F0(1);
        return true;
    case 19:
        out->FUN_0091F9A0(v22()->FUN_0092A6A0(&strings.quality, "HIGH"));
        ReleaseIntern(strings.quality);
        return true;
    case 17:
        if (flags & 0x180)
        {
            out->FUN_0091F9F0((flags & 0x180) == 0x180);
        }
        else
        {
            out->FUN_00983360();
            out->type = 1;
        }
        return true;
    case 18:
        out->FUN_0091F9D0(0.0);
        return true;
    case 20: {
        float mouseY;
        GPoint<float> result;
        const GPoint<float> &mouse = v16()->mouse;
        mouseY = mouse.y;
        geometry.point.x = mouse.x;
        geometry.point.y = mouseY;
        FUN_0092AB10(&geometry.inverseSource);
        geometry.inverseSource.TransformByInverse(&result, geometry.point);
        out->FUN_0091F9D0(FUN_00920130(floor(result.x + 0.5)));
        return true;
    }
    case 21: {
        float mouseY;
        GPoint<float> result;
        const GPoint<float> &mouse = v16()->mouse;
        mouseY = mouse.y;
        geometry.point.x = mouse.x;
        geometry.point.y = mouseY;
        FUN_0092AB10(&geometry.inverseSource);
        geometry.inverseSource.TransformByInverse(&result, geometry.point);
        out->FUN_0091F9D0(FUN_00920130(floor(result.y + 0.5)));
        return true;
    }
    case 29:
        if (flags & 0x60)
        {
            out->FUN_0091F9F0((flags & 0x60) == 0x60);
        }
        else
        {
            out->FUN_00983360();
            out->type = 0;
        }
        return true;
    case 30:
        out->FUN_0091F9D0(depth);
        return true;
    case 31:
        if (flags & 0x600)
            out->FUN_0091F9F0((flags & 0x600) == 0x600);
        else
            return false;
        return true;
    default:
        return false;
    }
}

struct Ref;
struct RefOps
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefOps *unk8;
};
struct RangeEntry
{
    int unk0, start;
    unsigned length;
    Ref *ref;
};
struct IndexRange
{
    RangeEntry *data;
    unsigned count;
};
struct CursorState
{
    int pad[3];
    Ref *ref;
    int pad10[3];
    IndexRange *owner;
    unsigned index;
    RangeEntry *FUN_00987770();
    void FUN_00987800();
};
struct Owner_009898A0
{
    unsigned short *text;
    CursorState *FUN_009898A0(CursorState *, int);
};
struct Unknown
{
    void FUN_0098AF20();
    void FUN_0098AFE0(int, unsigned, Ref **);
};
struct Buffer
{
    int pad[9];
    unsigned short unk24;
    void FUN_0098B5C0(unsigned, const unsigned short *, unsigned, unsigned, Ref *);
    void FUN_0098BD90(unsigned, Owner_009898A0 *, int, int, unsigned);
};
// Inserts text and copies the corresponding formatting ranges.
// From src/ThirdParty_Scaleform/0x0098BD90_FUN_0098BD90.cpp
// FUNCTION: 0x0098BD90
void Buffer::FUN_0098BD90(unsigned a, Owner_009898A0 *source, int start, int dest, unsigned count)
{
    if (count > 0)
    {
        FUN_0098B5C0(a, source->text + start, dest, count, 0);
        CursorState cursor;
        source->FUN_009898A0(&cursor, start);
        unsigned left = count;
        while (cursor.index < cursor.owner->count && left > 0)
        {
            RangeEntry *entry = cursor.FUN_00987770();
            int offset;
            unsigned length = entry->length;
            if (entry->start < start)
            {
                offset = 0;
                length -= start;
                __assume(length <= 0xffffffffu);
                length += entry->start;
            }
            else
                offset = entry->start - start;
            if (length >= left)
                length = left;
            if (entry->ref)
                ((Unknown *)((char *)this + 0x10))->FUN_0098AFE0(offset + dest, length, &entry->ref);
            left -= length;
            cursor.FUN_00987800();
        }
        ((Unknown *)this)->FUN_0098AF20();
        ++unk24;
        if (cursor.ref)
            cursor.ref->unk8->release(cursor.ref, 0);
    }
}

struct RefObj
{
    int unk0[3];
    int refs;
    unsigned hash;
    void FUN_009802B0();
};
struct State
{
    void *unk0;
    void *unk4;
    unsigned char unk8;
    char pad[3];
};
struct Value
{
    unsigned char type;
    char pad[15];
    void FUN_00983360();
};
struct Entry
{
    int next;
    RefObj *ref;
    State state;
    Value value;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
    void FUN_0099C470(RefObj **, unsigned);
};
void __fastcall FUN_00926390(Table **);
void __fastcall FUN_00980BF0(State *);

// Resizes a hash table and transfers its occupied entries.
// From src/ThirdParty_Scaleform/0x0099BFB0_FUN_0099BFB0.cpp
// FUNCTION: 0x0099BFB0
void __fastcall FUN_0099BFB0(Table **self, void *, unsigned size)
{
    if (size <= 0)
    {
        FUN_00926390(self);
        return;
    }
    unsigned n;
    if (size < 8)
        n = 8;
    else
    {
        float v = (float)log((float)(size - 1));
        v = (float)(v / 0.6931471824645996);
        v = (float)(v + 1.0);
        n = 1 << (unsigned)v;
    }
    Table *t = 0;
    t = (Table *)GMemory::Alloc(n * 36 + 8);
    t->count = 0;
    t->mask = n - 1;
    for (unsigned i = 0; i < n; ++i)
        t->entries[i].next = -2;
    if (*self)
    {
        unsigned count = (*self)->mask + 1;
        unsigned i = 0;
        do
        {
            Entry *e = (*self)->entries + i;
            if (-2 != e->next)
            {
                RefObj **refSlot = &e->ref;
                ((Table *)&t)->FUN_0099C470(refSlot, (*refSlot)->hash);
                State *state = (State *)(refSlot + 1);
                Value *value = (Value *)((char *)state + 12);
                if (value->type >= 5)
                    value->FUN_00983360();
                FUN_00980BF0(state);
                RefObj *ref = *refSlot;
                if (--ref->refs == 0)
                    ref->FUN_009802B0();
                e->next = -2;
            }
            ++i;
        } while (--count);
        GMemory::Free(*self);
    }
    *self = t;
    t = 0;
    FUN_00926390(&t);
}
