#include <windows.h>
#include <new>
#include "GFxLoadQueueEntryMT.h"
#include "GRefCountBaseImpl.h"
#include "GFxLoadStates.h"

class GFxTask;
namespace CSSHeader
{
#include "GFxLoadCSSTask.h"
}
using CSSHeader::GFxLoadCSSTask;

struct RefCountOps
{
    void(__fastcall *addRef)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};
__forceinline void AddRef(GRefCountBaseImpl *p)
{
    p->AddRef();
}
__forceinline void Release(GRefCountBaseImpl *p)
{
    p->Release();
}
template <class T> struct AdoptPtr
{
    T *p;
    __forceinline AdoptPtr() : p(0)
    {
    }
    __declspec(nothrow) __forceinline operator T *() const throw()
    {
        return p;
    }
    __forceinline void Attach(T *next)
    {
        if (p)
            Release((GRefCountBaseImpl *)p);
        p = next;
    }
};

struct StringData
{
    int unk0, unk4;
    LONG refs;
};

struct RefData
{
    StringData *data;
    RefData *FUN_0090F280();
    __forceinline RefData()
    {
        FUN_0090F280();
    }
    __forceinline ~RefData() throw()
    {
        StringData *value = data;
        if (InterlockedExchangeAdd(&value->refs, -1) - 1 == 0)
            GMemory::Free(value);
    }
};

struct GASValue
{
    unsigned char type;
    char pad1[3];
    unsigned unk4, unk8, unkC;
    GASValue *FUN_00982A50(const GASValue *source) throw();
    __forceinline GASValue(const GASValue &other) throw()
    {
        FUN_00982A50(&other);
    }
};

struct ObjectRef
{
    GRefCountBaseImpl *p;
    __forceinline ObjectRef(const ObjectRef &other) throw()
    {
        GRefCountBaseImpl *value = other.p;
        if (value)
            AddRef(value);
        p = other.p;
    }
};

struct CSSTarget
{
    GASValue value;
    ObjectRef object;
};

struct LoadRequest
{
    int pad0[3];
    RefData url;
    int pad10[16];
    CSSTarget target;
};

struct TaskState : GRefCountBaseImpl
{
    virtual bool Submit(GFxTask *);
};

struct GFxMovieDefImpl
{
    int pad0[5];
    GRefCountBaseImpl *unk14;
};

// Slot zero returns the movie's shared state in this caller.
struct MovieStateAccess
{
    virtual GFxSharedState *GetSharedState();
};
class MovieSharedState : public GFxSharedState
{
  public:
    __declspec(nothrow) __forceinline TaskState *GetTaskManager() throw()
    {
        return (TaskState *)GetStateAddRef(GFxState::State_TaskManager);
    }
};
class GFxMovie : public GRefCountBase<GFxMovie>, public MovieSharedState
{
};
class GFxMovieView : public GFxMovie
{
};
class GFxActionPriority
{
};
class GFxMovieRoot : public GFxMovieView, public GFxActionPriority
{
  public:
    int pad18[4];
    GFxMovieDefImpl *unk28;
    bool FUN_0094E4C0(RefData *path);
};

// The verified constructor's last two arguments form the original 20-byte
// CSS target. Keep its nontrivial aggregate copy at the call boundary.
struct CSSConstructorABI
{
    GFxLoadCSSTask *FUN_0094F900(CSSHeader::GFxRCObj *, CSSHeader::GFxRCInner **, CSSHeader::GFxRCInner **,
                                 CSSTarget) throw();
};
__forceinline GFxLoadCSSTask *ConstructCSSTask(GFxLoadCSSTask *memory, LoadRequest *entry,
                                               AdoptPtr<GFxLoadStates> &states, RefData &path)
{
    return ((CSSConstructorABI *)memory)
        ->FUN_0094F900((CSSHeader::GFxRCObj *)(GFxLoadStates *)states, (CSSHeader::GFxRCInner **)&path,
                       (CSSHeader::GFxRCInner **)&entry->url, entry->target);
}

class GFxLoadQueueEntryMT_LoadCSS : public GFxLoadQueueEntryMT
{
  public:
    GFxLoadQueueEntryMT_LoadCSS(LoadRequest *, GFxMovieRoot *) throw();
    virtual ~GFxLoadQueueEntryMT_LoadCSS() throw();
    virtual bool Run();
    AdoptPtr<GFxLoadCSSTask> task;
    AdoptPtr<GFxLoadStates> states;
};

// Creates the CSS load task and submits it to the movie root's task manager.
// From src/ThirdParty_Scaleform/0x00953EF0_FUN_00953EF0.cpp
// FUNCTION: 0x00953EF0
GFxLoadQueueEntryMT_LoadCSS::GFxLoadQueueEntryMT_LoadCSS(LoadRequest *entry, GFxMovieRoot *movie) throw()
    : GFxLoadQueueEntryMT(entry, movie)
{
    GFxLoadStates *loadStates =
        static_cast<GFxLoadStates *>(GFxMovieDefBindStates::operator new(sizeof(GFxLoadStates)));
    if (loadStates)
    {
        GRefCountBaseImpl *loader = ((GFxMovieRoot *)unkC)->unk28->unk14;
        loadStates = ::new (loadStates) GFxLoadStates(
            (GFxLoaderImpl *)loader, ((MovieStateAccess *)(unkC + sizeof(GRefCountBaseImpl)))->GetSharedState(), 0);
    }
    else
    {
        loadStates = 0;
    }
    states.Attach(loadStates);
    RefData path;
    ((GFxMovieRoot *)unkC)->FUN_0094E4C0(&path);

    GFxLoadCSSTask *memory = static_cast<GFxLoadCSSTask *>(GFxMovieDefBindStates::operator new(sizeof(GFxLoadCSSTask)));
    GFxLoadCSSTask *loadTask = memory ? ConstructCSSTask(memory, entry, states, path) : 0;
    task.Attach(loadTask);
    TaskState *manager = ((GFxMovieRoot *)unkC)->GetTaskManager();
    manager->Submit((GFxTask *)task.p);
    Release(manager);
}

struct Rect
{
    float x1, y1, x2, y2;
    Rect()
    {
    }
    Rect(const Rect &r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2)
    {
    }
};
struct GMatrix2D;
struct Context
{
    char pad[0x18];
    unsigned count;
};

class GFxButtonCharacter
{
  public:
    char pad[0x98];
    Context *data;
    Rect *FUN_00970E90(Rect *, const GMatrix2D *, int);
    Rect *GetRectBounds(Rect *, const GMatrix2D *);
};
// Combines the nonempty bounds of the button's records.
// From src/ThirdParty_Scaleform/0x00971720_FUN_00971720.cpp
// FUNCTION: 0x00971720
Rect *GFxButtonCharacter::GetRectBounds(Rect *__restrict out, const GMatrix2D *matrix)
{
    out->x1 = 0.0f;
    out->y1 = 0.0f;
    out->x2 = 0.0f;
    out->y2 = 0.0f;
    unsigned i = 0;
    bool found = false;
    while (i < data->count)
    {
        Rect temp;
        Rect r(*FUN_00970E90(&temp, matrix, i));
        Rect *p = &r;
        float x1 = p->x1, y1 = p->y1, x2 = p->x2, y2 = p->y2;
        if (x2 != x1 || y2 != y1)
        {
            if (!found)
            {
                found = true;
                out->x1 = x1;
                out->y1 = y1;
                out->x2 = x2;
                out->y2 = y2;
            }
            else
            {
                Rect result;
                result.x1 = out->x1 > x1 ? x1 : out->x1;
                result.x2 = out->x2 > x2 ? out->x2 : x2;
                result.y1 = out->y1 > y1 ? y1 : out->y1;
                result.y2 = out->y2 > y2 ? out->y2 : y2;
                out->x1 = result.x1;
                out->y1 = result.y1;
                out->x2 = result.x2;
                out->y2 = result.y2;
            }
        }
        ++i;
    }
    return out;
}

struct Value
{
    int x;
    Value(const Value &v) : x(v.x)
    {
    }
};
struct GFxASCharacter
{
    char pad0[0x14];
    Value value;
    int unk18;
    char pad1C[8];
    void *unk24;
    char pad28[0x7c];
    void FUN_00965110(int a, Value b);
    void RemoveDisplayObject();
    __forceinline int GetDepth() const
    {
        return unk18;
    }
};
struct GASObjectInterface
{
    virtual void v0();
    virtual void v1();
    virtual int GetType();
    GFxASCharacter *ToSprite();
};
// Forwards the stored value pair to its enclosing sprite when the embedded
// object resolves.
// From src/ThirdParty_Scaleform/0x0097B5A0_FUN_0097B5A0.cpp
// FUNCTION: 0x0097B5A0
void GFxASCharacter::RemoveDisplayObject()
{
    if (unk24)
    {
        GFxASCharacter *target = ((GASObjectInterface *)((char *)unk24 + 0x6c))->ToSprite();
        if (target)
            target->FUN_00965110(GetDepth(), value);
    }
}

template <class T> struct GPoint
{
    T x, y;
};
struct GMatrix2D
{
    float m[6];
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
class ScaleformThing
{
  public:
    bool FUN_00967F80();
};
class GFxGenericCharacter;
class GFxShape
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual bool f4(GPoint<float> *, int, GFxGenericCharacter *);
};
class GFxType
{
  public:
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
class GFxGenericCharacter
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual bool f3();
    char pad4[0x20];
    GFxGenericCharacter *unk24;
    char pad28[0x20];
    GMatrix2D matrix;
    char pad60[8];
    short unk68;
    char pad6a[2];
    GFxShape *shape;
    char pad70[0x150];
    ScaleformThing *unk1c0;
    GFxGenericCharacter *GetTopMostMouseEntity(const GPoint<float> &, bool, GFxGenericCharacter *);
};
// Transforms a point and searches the character's parent chain.
// From src/ThirdParty_Scaleform/0x0097BEE0_FUN_0097BEE0.cpp
// FUNCTION: 0x0097BEE0
GFxGenericCharacter *GFxGenericCharacter::GetTopMostMouseEntity(const GPoint<float> &p, bool flag,
                                                                GFxGenericCharacter *stop)
{
    if (!f3())
        return 0;
    GMatrix2D m;
    GPoint<float> out;
    m.m[0] = matrix.m[0];
    m.m[1] = matrix.m[1];
    m.m[2] = matrix.m[2];
    m.m[3] = matrix.m[3];
    m.m[4] = matrix.m[4];
    m.m[5] = matrix.m[5];
    m.TransformByInverse(&out, p);
    if (unk68 == 0 && shape->f4(&out, 1, this))
    {
        GFxGenericCharacter *cur = unk24;
        while (cur)
        {
            if (((GFxType *)&cur->shape)->f2() != 2)
                return 0;
            if ((flag || ((ScaleformThing *)cur)->FUN_00967F80() || (cur->unk1c0 && cur->unk1c0->FUN_00967F80())) &&
                (!stop || stop != cur))
                return cur;
            cur = cur->unk24;
        }
    }
    return 0;
}

struct GFxTextFormat;
struct RefOps
{
    void(__thiscall *AddRef)(GFxTextFormat *);
    void(__fastcall *Release)(GFxTextFormat *, int);
};
struct GFxTextFormat
{
    int unk0;
    unsigned unk4;
    RefOps *unk8;
    int pad[8];
    GFxTextFormat(const GFxTextFormat &) throw();
    ~GFxTextFormat() throw();
    RefOps *ops()
    {
        return *(RefOps **)((char *)this + 8);
    }
    GFxTextFormat *FUN_009A0EE0(GFxTextFormat *, int);
};
struct Owner_009898A0
{
    unsigned short *chars;
    char pad[24];
    unsigned FUN_00985120();
    int FUN_0098A030(int);
};
struct Entry
{
    GFxTextFormat *format;
    unsigned pos;
    unsigned short ch;
};
struct Iterator
{
    Entry *FUN_00987910();
};

struct FormatAllocator
{
    GFxTextFormat *FUN_0098B7D0(GFxTextFormat *);
};
struct Source
{
    char pad[24];
    FormatAllocator *allocator;
    Owner_009898A0 data;
    unsigned end;
    __forceinline unsigned GetSize()
    {
        return data.FUN_00985120();
    }
    __forceinline unsigned GetEnd()
    {
        return end;
    }
    __forceinline unsigned short GetChar(unsigned i)
    {
        return data.chars[i];
    }
    __forceinline int GetN(unsigned i)
    {
        return data.FUN_0098A030(i);
    }
};
struct State
{
    char pad[0x14d];
    unsigned char flags;
};
struct Position
{
    char pad[0x1c];
    unsigned pos;
};

struct ScaleformUnknown
{
    char pad[0x1c];
    Source *source;
    char pad20[8];
    unsigned index;
    State *state;
    Position *position;
    char pad34[0x18];
    Iterator iter;
    char pad50[0x1c];
    GFxTextFormat *format;
    unsigned offset;
    unsigned short ch;
    GFxTextFormat **FUN_00993D90();
};
// Retrieves the current character and its text format.
// From src/ThirdParty_Scaleform/0x00993D90_FUN_00993D90.cpp
// FUNCTION: 0x00993D90
GFxTextFormat **ScaleformUnknown::FUN_00993D90()
{
    offset = iter.FUN_00987910()->pos;
    if (source && source->GetSize() > 0)
    {
        unsigned p = position->pos + offset;
        Source *src = source;
        if (p >= src->GetEnd())
        {
            if (p == src->GetEnd() && index < src->GetSize())
            {
                Entry *cur = iter.FUN_00987910();
                unsigned i = index;
                offset = cur->pos + i;
                ch = source->GetChar(i);
                int n = source->GetN(i);
                GFxTextFormat *f = iter.FUN_00987910()->format;
                FormatAllocator *alloc = source->allocator;
                int storage[11];
                GFxTextFormat *tmp = (GFxTextFormat *)storage;
                GFxTextFormat *result = alloc->FUN_0098B7D0(f->FUN_009A0EE0(tmp, n));
                if (format)
                    format->ops()->Release(format, 0);
                format = result;
                tmp->~GFxTextFormat();
                return &format;
            }
            Entry *e = iter.FUN_00987910();
            unsigned n = source->GetSize();
            offset = e->pos + n;
        }
    }
    Entry *e = iter.FUN_00987910();
    GFxTextFormat **out = &format;
    if (e->format)
        e->format->ops()->AddRef(e->format);
    if (*out)
        (*out)->ops()->Release(*out, 0);
    *out = e->format;
    if ((state->flags & 0x10) && iter.FUN_00987910()->ch)
        ch = '*';
    else
        ch = iter.FUN_00987910()->ch;
    return out;
}

struct Key
{
    int unk0, unk4, unk8, unkC;
    unsigned hash;
};
struct Buckets
{
    int unk0;
    unsigned mask;
};
struct Table;
struct FindResult
{
    Table *table;
    int index;
};
struct Table
{
    Buckets *buckets;
    int FUN_0099B9D0(Key **key, unsigned hash);
    FindResult Find(Key **key);
    FindResult FUN_0099CFC0(Key **key, bool fast);
    __forceinline FindResult Fast(Key **key)
    {
        FindResult r;
        if (buckets)
        {
            int i = FUN_0099B9D0(key, (*key)->hash & buckets->mask);
            if (i >= 0)
            {
                r.table = this;
                r.index = i;
                return r;
            }
        }
        r.table = 0;
        r.index = 0;
        return r;
    }
};
// Looks up a key, optionally using its existing hash directly.
// From src/ThirdParty_Scaleform/0x0099CFC0_FUN_0099CFC0.cpp
// FUNCTION: 0x0099CFC0
FindResult Table::FUN_0099CFC0(Key **key, bool fast)
{
    FindResult r;
    FindResult *p;
    if (fast)
    {
        if (buckets)
        {
            int i = FUN_0099B9D0(key, (*key)->hash & buckets->mask);
            if (i >= 0)
            {
                r.index = i;
                r.table = this;
                p = &r;
                goto done;
            }
        }
        r.table = 0;
        r.index = 0;
        p = &r;
    }
    else
    {
        p = &Find(key);
    }
done:
    return *p;
}
