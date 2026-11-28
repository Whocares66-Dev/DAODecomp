struct Rect
{
    float x1, y1, x2, y2;
};
struct Record
{
    char pad[0x44];
    unsigned char flags;
    char pad2[3];
};
struct Data
{
    char pad[0x14];
    Record *records;
    unsigned count;
};
class GFxButtonCharacter
{
  public:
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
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
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual Rect *v73(Rect *, void *, unsigned);
    char pad[0x94];
    Data *data;
    char pad2[0x18];
    int state;
    Rect *FUN_00971580(Rect *, void *);
};
// Computes the union of bounds for the active button records.
// From src/ThirdParty_Scaleform/0x00971580_FUN_00971580.cpp
// FUNCTION: 0x00971580
Rect *GFxButtonCharacter::FUN_00971580(Rect *__restrict out, void *matrix)
{
    out->x1 = 0.0f;
    out->y1 = 0.0f;
    Data *d = data;
    out->x2 = 0.0f;
    out->y2 = 0.0f;
    bool found = false;
    for (unsigned i = 0; i < d->count; ++i)
    {
        Record *r = &d->records[i];
        if (state == 0)
        {
            if (r->flags & 8)
                goto active;
            goto next;
        }
        else if (state == 1)
        {
            if (r->flags & 2)
                goto active;
            goto next;
        }
        else if (state == 2)
        {
            if (!(r->flags & 4))
                goto next;
        }
        else
            goto next;
    active: {
        Rect temp;
        Rect *p = v73(&temp, matrix, i);
        Rect a;
        a.x1 = p->x1;
        a.y1 = p->y1;
        a.x2 = p->x2;
        a.y2 = p->y2;
        if (a.x2 != a.x1 || a.y2 != a.y1)
        {
            if (!found)
            {
                found = true;
                out->x1 = a.x1;
                out->y1 = a.y1;
                out->x2 = a.x2;
                out->y2 = a.y2;
            }
            else
            {
                Rect b;
                b.x1 = out->x1 > a.x1 ? a.x1 : out->x1;
                b.x2 = a.x2 < out->x2 ? out->x2 : a.x2;
                b.y1 = out->y1 > a.y1 ? a.y1 : out->y1;
                b.y2 = a.y2 < out->y2 ? out->y2 : a.y2;
                out->x1 = b.x1;
                out->y1 = b.y1;
                out->x2 = b.x2;
                out->y2 = b.y2;
            }
        }
    }
    next:
        d = data;
    }
    return out;
}

struct GMemory
{
    static void *__stdcall Alloc(unsigned size);
};

struct GRefCountedObject
{
    virtual void vf00();
    void AddRef();
};

void __fastcall FUN_00948990(GRefCountedObject *);
void __cdecl FUN_00917490(void *, const char *, ...);

struct GFxShapeBase : GRefCountedObject
{
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void GetBounds(Rect *);

    Rect bounds;
    int unk14[6];
    unsigned char unk2C, unk2D;

    __forceinline void SetBounds(float x1, float y1, float x2, float y2)
    {
        Rect *r = &bounds;
        r->x1 = x1;
        r->y1 = y1;
        r->x2 = x2;
        r->y2 = y2;
    }
};

struct GFxShapeNoStyles : GFxShapeBase
{
    int unk30[7];
    GFxShapeNoStyles(unsigned) throw();
    static __forceinline void *operator new(unsigned size) throw()
    {
        return GMemory::Alloc(size);
    }
};

struct GFxFont
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual bool vf10(unsigned index, unsigned size);
    virtual void vf14();
    virtual GFxShapeBase *vf18(unsigned index, unsigned size);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30(unsigned index, Rect *bounds);

    int unk04[6];
    unsigned flags;
};

struct GFxFontResource
{
    int unk0[3];
    GFxFont *data;
    void FUN_00963930(void *);
};

struct Key
{
    GFxFontResource *font;
    unsigned short index;
    unsigned char size, flags;

    Key()
    {
    }
    __forceinline Key(GFxFontResource *font, unsigned index, unsigned size, unsigned flags)
        : font(font), index((unsigned short)index), size((unsigned char)size), flags((unsigned char)(flags & 3))
    {
    }
};

struct Entry
{
    Entry *next;
    Entry *prev;
    GFxFontResource *font;
    unsigned short index;
    unsigned char size, flags;
    GFxShapeNoStyles *shape;

    __forceinline void Remove()
    {
        next->prev = prev;
        prev->next = next;
    }

    __forceinline void MoveFirst(Entry *node)
    {
        node->Remove();
        node->next = next;
        node->prev = this;
        next->prev = node;
        next = node;
    }
};

struct Table
{
    unsigned count, mask;
};

struct FontBucket
{
    unsigned next, hash;
    GFxFontResource *value;
};

struct FontTable
{
    unsigned count, mask;
    FontBucket entries[1];
};

struct GlyphBucket
{
    int next;
    Key key;
    Entry *value;
};

__forceinline unsigned HashKey(const Key &key)
{
    return key.flags ^ key.size ^ key.index ^ ((unsigned)key.font >> 6) ^ (unsigned)key.font;
}

struct HashTable
{
    Table *table;

    void FUN_00973510(unsigned);
    int FUN_00972830(GFxFontResource **, unsigned);
    void FUN_00972D00(GFxFontResource **, unsigned);
    int FUN_00973830(const Key *, unsigned);
    void FUN_00973950(const Key *);
    void FUN_00974E10(const Key *, Entry **);

    __forceinline void *FindFont(GFxFontResource **font)
    {
        Table *t = table;
        if (!t)
            return 0;
        int i = FUN_00972830(font, (((unsigned)*font >> 6) ^ (unsigned)*font) & t->mask);
        if (i < 0)
            return 0;
        return (char *)t + 16 + i * 12;
    }

    __forceinline Entry **Find(const Key &key)
    {
        if (!table)
            return 0;
        int i = FUN_00973830(&key, HashKey(key) & table->mask);
        if (i < 0)
            return 0;
        Key *stored = (Key *)((char *)table + 12 + i * 16);
        return stored ? (Entry **)(stored + 1) : 0;
    }
};

int HashTable::FUN_00972830(GFxFontResource **key, unsigned hash)
{
    const FontTable *t = (FontTable *)table;
    unsigned i = hash;
    const FontBucket *bucket = &t->entries[i];
    if (bucket->next != unsigned(-2) && bucket->hash == hash)
    {
        while (bucket->hash != hash || bucket->value != *key)
        {
            i = bucket->next;
            if (i == unsigned(-1))
                return -1;
            bucket = &t->entries[i];
        }
        return i;
    }
    return -1;
}

void HashTable::FUN_00972D00(GFxFontResource **value, unsigned hash)
{
    if (!table)
        FUN_00973510(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_00973510(table->mask * 2 + 2);

    hash &= table->mask;
    ++table->count;
    FontTable *t = (FontTable *)table;
    FontBucket *bucket = &t->entries[hash];
    unsigned next = bucket->next;
    if (next == unsigned(-2))
    {
        bucket->next = -1;
        bucket->value = *value;
        bucket->hash = hash;
        return;
    }

    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != unsigned(-2));

    FontBucket *freeBucket = &t->entries[freeIndex];
    if (bucket->hash == hash)
    {
        if (freeBucket)
            *freeBucket = *bucket;
        bucket->value = *value;
        bucket->next = freeIndex;
        bucket->hash = hash;
    }
    else
    {
        FontBucket *prev = &t->entries[bucket->hash];
        while (prev->next != hash)
            prev = &t->entries[prev->next];
        if (freeBucket)
            *freeBucket = *bucket;
        prev->next = freeIndex;
        bucket->value = *value;
        bucket->next = -1;
        bucket->hash = hash;
    }
}

int HashTable::FUN_00973830(const Key *needle, unsigned hash)
{
    const GlyphBucket *buckets = (const GlyphBucket *)(table + 1);
    unsigned i = hash;
    if (buckets[i].next == -2 || (HashKey(buckets[i].key) & table->mask) != hash)
        return -1;
    do
    {
        const Key &key = buckets[i].key;
        if ((HashKey(key) & table->mask) == hash && key.font == needle->font && key.index == needle->index &&
            key.size == needle->size && key.flags == needle->flags)
            return i;
        i = buckets[i].next;
    } while (i != unsigned(-1));
    return -1;
}

struct Pool
{
    int unk0[3];
    Entry *freeList;
    void *Get();
};

struct GFxFontCacheManagerImpl
{
    int unk0[5];
    bool active;
    char unk15;
    bool warn;
    char unk17;
    int unk18[(0x8e8 - 0x18) / 4];
    HashTable fonts;
    Pool pool;
    Entry *next;
    Entry *prev;
    HashTable cache;
    int unk908[(0x9d8 - 0x908) / 4];
    unsigned limit;

    void FUN_00975150(GFxShapeNoStyles *, GFxShapeBase *, Rect *, bool, bool);
    GFxShapeNoStyles *FUN_00975610(GFxFontResource *, unsigned, unsigned, bool, bool, void *);

    __forceinline void Prepend(Entry *node)
    {
        Entry *first = next;
        node->prev = (Entry *)&next;
        node->next = first;
        next->prev = node;
        next = node;
    }
};

// Retrieves a vector glyph and moves it to the front of the cache, evicting an
// unlocked glyph if needed.
// From src/ThirdParty_Scaleform/0x00975610_FUN_00975610.cpp
// FUNCTION: 0x00975610
GFxShapeNoStyles *GFxFontCacheManagerImpl::FUN_00975610(GFxFontResource *font, unsigned index, unsigned size,
                                                        bool styleA, bool styleB, void *context)
{
    GFxFontResource *resource = font;
    if (!fonts.FindFont(&font))
    {
        fonts.FUN_00972D00(&font, ((unsigned)resource >> 6) ^ (unsigned)resource);
        resource->FUN_00963930((char *)this + 4);
    }
    if (!((unsigned char)(resource->data->flags >> 5) & 1) || !resource->data->vf10(index, size))
        size = 0;

    unsigned flags = (styleA ? 2 : 0) | (styleB ? 1 : 0);
    Entry **found;
    {
        Key key(resource, index, size, flags);
        found = cache.Find(key);
    }
    if (found)
    {
        Entry *node = *found;
        ((Entry *)&next)->MoveFirst(node);
        if (active)
            (*found)->flags |= 0x80;
        (*found)->shape->AddRef();
        return (*found)->shape;
    }

    GFxShapeBase *source = resource->data->vf18(index, size);
    if (!source)
        return 0;

    Entry *node;
    unsigned count = (unsigned)cache.table;
    if (count)
        count = cache.table->count;
    if (count >= limit)
    {
        node = prev;
        if (node->flags & 0x80)
        {
            if (context && warn)
                FUN_00917490((char *)context + 20, "Warning: Increase vector glyph cache capacity - "
                                                   "SetMaxVectorCacheSize().\n");
            warn = false;
            FUN_00948990(source);
            return 0;
        }

        FUN_00948990(node->shape);
        {
            Entry *__restrict old = node;
            Key key;
            key.font = old->font;
            key.index = old->index;
            key.size = old->size;
            key.flags = old->flags & 3;
            cache.FUN_00973950(&key);
        }
        node->Remove();
        Entry *freed = node;
        freed->prev = pool.freeList;
        pool.freeList = freed;
    }

    node = (Entry *)pool.Get();
    node->font = resource;
    node->index = (unsigned short)index;
    node->size = (unsigned char)size;
    node->flags = (unsigned char)flags;
    GFxShapeNoStyles *shape = new GFxShapeNoStyles(0xf2);
    node->shape = shape;
    Rect bounds;
    if (source->unk2D)
        source->GetBounds(&bounds);
    else
        resource->data->vf30(index, &bounds);
    FUN_00975150(node->shape, source, &bounds, styleA, styleB);
    node->shape->SetBounds(bounds.x1, bounds.y1, bounds.x2, bounds.y2);
    node->shape->unk2C |= 0x10;
    node->shape->unk2C |= 8;
    node->shape->unk2D = source->unk2D;

    Prepend(node);
    {
        Key key(resource, index, size, flags);
        cache.FUN_00974E10(&key, &node);
    }
    if (active)
        node->flags |= 0x80;
    node->shape->AddRef();
    GFxShapeNoStyles *result = node->shape;
    FUN_00948990(source);
    return result;
}

struct Pair
{
    unsigned *p;
    unsigned extra;
};
static struct
{
    void FUN_0097A6E0(Pair *value, unsigned hash);
    // Passes a pointer and associated value with a hash of the pointed-to data.
    // From src/ThirdParty_Scaleform/0x0097A8A0_FUN_0097A8A0.cpp
    // FUNCTION: 0x0097A8A0
    __declspec(noinline) void FUN_0097A8A0(unsigned *p, unsigned extra)
    {
        Pair value = {p, extra};
        FUN_0097A6E0(&value, (*p >> 6) ^ p[2] ^ *p);
    }
} instance;
void use()
{
    instance.FUN_0097A8A0(0, 0);
}

static struct
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual char *f40();
    // Sets byte 0x9ca on the object returned by virtual slot 0x40.
    // From src/ThirdParty_Scaleform/0x0097B020_FUN_0097B020.cpp
    // FUNCTION: 0x0097B020
    void FUN_0097B020()
    {
        f40()[0x9ca] = 1;
    }
} object;
void force_emit()
{
    object.FUN_0097B020();
}

struct GFxASCharacter;
class GASStringContext;
class GASString;
struct Handler
{
    char pad0[8];
    struct Lock
    {
        void(__thiscall *LockIt)(Handler *);
        void(__fastcall *UnlockIt)(Handler *, int);
    } *lock;
    char padC[4];
    struct Interface
    {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual bool f8(void *, unsigned *);
    } iface;
};
struct GFxASCharacter
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c();
    virtual void f90();
    virtual void f94();
    virtual void f98();
    virtual void f9c();
    virtual void fa0();
    virtual void fa4();
    virtual void fa8();
    virtual void fac();
    virtual void fb0();
    virtual void fb4();
    virtual void fb8();
    virtual void fbc();
    virtual void fc0();
    virtual void fc4();
    virtual void fc8();
    virtual void fcc();
    virtual void fd0();
    virtual void fd4();
    virtual Handler *fd8();
    virtual void fdc();
    virtual void fe0();
    virtual void fe4();
    virtual void fe8();
    virtual unsigned fec();
    char pad4[0x88];
    unsigned short unk8C;
    int FUN_0097ED00(unsigned *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
};
bool __cdecl FUN_0097BA20(unsigned *, int);
// Handles a character property and delegates to its associated handler.
// From src/ThirdParty_Scaleform/0x0097EE60_FUN_0097EE60.cpp
// FUNCTION: 0x0097EE60
bool GFxASCharacter::DeleteMember(GASStringContext *psc, const GASString &name)
{
    void *a = psc;
    unsigned *b = (unsigned *)&name;

    if (FUN_0097BA20(b, 0))
    {
        GFxASCharacter *character = (GFxASCharacter *)((char *)this - 0x6c);
        int i = character->FUN_0097ED00(b);
        if (i != -1 && i <= 31 && ((1 << i) & character->fec()))
        {
            if (i == 31)
            {
                character->unk8C &= 0xf9ff;
                return true;
            }
            return false;
        }
    }
    Handler *h = ((GFxASCharacter *)((char *)this - 0x6c))->fd8();
    if (h)
    {
        h->lock->LockIt(h);
        if (h->iface.f8(a, b))
        {
            h->lock->UnlockIt(h, 0);
            return true;
        }
        h->lock->UnlockIt(h, 0);
    }
    return false;
}

struct Object;
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0;
    int unk4;
    Dispatch *unk8;
};
struct State
{
    Object *unk0;
    Object *unk4;
    unsigned char unk8;
};

void __fastcall FUN_00980BF0(State *state);

struct FUN_00980D20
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
    virtual void v11();
    virtual void v12(int **, void *, void *, unsigned char *);
    virtual void v13();
    virtual void v14();
    virtual void v15(int **a, int *b);
    void Run(int **param1, int *param2);
};

struct Sub
{
    void FUN_00931810(State *out, int **a);
};
struct Arg2
{
    char pad[0x10];
    Sub sub;
};

struct Wrap
{
    char pad[0x10];
    FUN_00980D20 member;
    void Do(int **p1, Arg2 *p2);
};

// Calls a virtual on the member, collects state and runs it, then releases.
// From src/ThirdParty_Scaleform/0x00980D80_FUN_00980D80.cpp
// FUNCTION: 0x00980D80
void Wrap::Do(int **p1, Arg2 *p2)
{
    State st;
    member.v15(p1, (int *)p2);
    p2->sub.FUN_00931810(&st, p1);
    if (st.unk0)
        member.Run(p1, (int *)&st);
    FUN_00980BF0(&st);
}
