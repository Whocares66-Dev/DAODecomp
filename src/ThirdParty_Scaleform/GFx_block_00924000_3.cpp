#include <new>

class GMemory
{
  public:
    static void __stdcall Free(void *);
};

struct RefObject;
struct RefVTable
{
    void *unk0;
    void(__fastcall *release)(RefObject *, int);
};
struct RefObject
{
    char pad0[8];
    RefVTable *unk8;
};
struct Reference
{
    RefObject *p;
    __forceinline Reference() : p(0)
    {
    }
    __forceinline ~Reference()
    {
        if (p)
            p->unk8->release(p, 0);
    }
};
struct Element
{
    int pad0[10];
    Reference unk28;
    int unk2C;
};
struct ArrayData
{
    Element *data;
    unsigned size;
    unsigned capacity;

    void FUN_00922B30(unsigned);
    void FUN_009244B0(unsigned);

    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned flags = capacity >> 30;
        if (flags)
        {
            if ((unsigned char)(flags >> 1) & 1)
            {
                if (requested < (capacity & 0x3fffffff))
                    return;
            }
            if (flags & 1)
                return;
        }
        static_cast<volatile unsigned &>(capacity) = capacity & 0xc0000000;
        Element *ptr = static_cast<Element *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
};

// Resizes the array, releasing discarded references and clearing references in
// new entries.

struct Ref
{
    int pad[3];
    int count;
    void FUN_009802B0();
};
struct Object;
struct Methods
{
    void(__fastcall *add)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int pad[2];
    Methods *methods;
};
struct Value
{
    Ref *ref;
    int unk4;
    Object *object;
    Value &FUN_009248F0(const Value &other);
};
// Copies the reference and object, updating their reference counts.

struct ScaleformThing;

struct IndexEntry
{
    int start;
    int length;
    int unk08[3];

    __forceinline bool Contains(int value) const
    {
        return value >= start && value <= start + length - 1;
    }

    __forceinline bool AtEnd(int value) const
    {
        return start + length == value;
    }
};

struct IndexResult
{
    ScaleformThing *owner;
    unsigned index;

    __forceinline IndexResult operator++(int);
    __forceinline bool Valid() const;
    __forceinline IndexEntry *operator->() const;
};

struct ScaleformThing
{
    IndexEntry *entries;
    unsigned count;

    int FUN_00922E00(int value);
    IndexResult FUN_00924770(int value);
    void FUN_00925440(int value, int amount);
};

__forceinline IndexResult IndexResult::operator++(int)
{
    IndexResult next = *this;
    if ((int)index < (int)owner->count)
        ++index;
    return next;
}

__forceinline bool IndexResult::Valid() const
{
    return (int)index >= 0 && index < owner->count;
}

__forceinline IndexEntry *IndexResult::operator->() const
{
    return &owner->entries[index];
}

IndexResult ScaleformThing::FUN_00924770(int value)
{
    int index = FUN_00922E00(value);
    IndexResult result;
    result.owner = this;
    result.index = 0;
    if (index < 0)
        result.index = 0;
    else if ((unsigned)index >= count)
        result.index = count - 1;
    else
        result.index = index;
    return result;
}

// Extends the range containing or ending at value and shifts the following
// ranges.

struct Obj;
struct ObjVT
{
    void(__fastcall *addRef)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad0[2];
    ObjVT *vt;
};
struct Shared
{
    int pad0[3];
    int refCount;
    void FUN_009802B0();
    __forceinline void Release()
    {
        if (--refCount == 0)
            FUN_009802B0();
    }
};
struct Inner
{
    int v;
    Obj *obj;
};
struct Src
{
    Shared **shared;
    Inner *inner;
};
struct Holder
{
    Shared *shared;
    int v;
    Obj *obj;
    void Assign(Src *src);
};

// Copy-assigns from src: shared refcount, a value, and a refcounted object
// pointer.

struct ScaleformUnknown
{
    int FUN_00985120();
    int FUN_009884B0();
    void FUN_0098CD20(const wchar_t *, int, unsigned, int, int, int);
};
struct Owner;
struct OwnerVtable
{
    void(__thiscall *add)(Owner *);
    void(__fastcall *release)(Owner *, int);
};
struct Owner
{
    char pad0[8];
    OwnerVtable *vtable;
    char padC[4];
    int unk10;
    char pad14[8];
    ScaleformUnknown unk1C;
    char pad20[24];
    int unk38;
    void FUN_00998DD0(const wchar_t *, int);
    void FUN_00998E30(unsigned);
};
struct Controller
{
    char pad0[0x1c];
    Owner *unk1C;
    void FUN_00999880(unsigned, char);
};
struct TextData
{
    char pad0[0x10];
    ScaleformUnknown *unk10;
    char pad14[0xfc];
    unsigned unk110;
    char pad114[8];
    Controller *unk11C;
};
struct GFxEditTextCharacter
{
    char pad0[0x9c];
    TextData *unk9C;
    void FUN_00927440();
    void FUN_009275F0(const wchar_t *, int);
};
int __cdecl FUN_0091F8A0(const wchar_t *);

extern const wchar_t DAT_00ADEF14[];
// Inserts text into the edit text character and updates its selection.

// From src/ThirdParty_Scaleform/0x009244B0_FUN_009244B0.cpp
// FUNCTION: 0x009244B0
void ArrayData::FUN_009244B0(unsigned count)
{
    unsigned old = size;
    size = count;
    for (unsigned i = count; i < old; ++i)
    {
        data[i].~Element();
    }

    unsigned packed = capacity;
    unsigned cap = packed & 0x3fffffff;
    if (!count)
    {
        ReserveZero(count);
    }
    else if (size > cap || size <= (cap >> 1))
    {
        FUN_00922B30((size >> 2) + size);
    }

    for (unsigned i = old; i < count; ++i)
    {
        new (data + i) Element;
    }
}

// From src/ThirdParty_Scaleform/0x009248F0_FUN_009248F0.cpp
// FUNCTION: 0x009248F0
Value &Value::FUN_009248F0(const Value &other)
{
    Ref *p = other.ref;
    ++p->count;
    Ref *old = ref;
    if (--old->count == 0)
        old->FUN_009802B0();
    ref = p;
    unk4 = other.unk4;
    Object *incoming = other.object;
    if (incoming)
        incoming->methods->add(incoming);
    if (object)
        object->methods->release(object, 0);
    object = other.object;
    return *this;
}

// From src/ThirdParty_Scaleform/0x00925440_FUN_00925440.cpp
// FUNCTION: 0x00925440
void ScaleformThing::FUN_00925440(int value, int amount)
{
    if (count > 0)
    {
        IndexResult it = FUN_00924770(value);
        if ((int)it.index < (int)it.owner->count)
        {
            IndexEntry *entry = &it.owner->entries[it.index];
            if (entry && (entry->Contains(value) || entry->AtEnd(value)))
                entry->length += amount;
        }

        for (it++; it.Valid(); it++)
            it->start += amount;
    }
}

// From src/ThirdParty_Scaleform/0x00925590_FUN_00925590.cpp
// FUNCTION: 0x00925590
void Holder::Assign(Src *src)
{
    Shared *s = *src->shared;
    s->refCount++;
    shared->Release();
    shared = s;
    Inner *in = src->inner;
    v = in->v;
    Obj *o = in->obj;
    if (o)
        o->vt->addRef(o);
    if (obj)
        obj->vt->release(obj, 0);
    obj = in->obj;
}

// From src/ThirdParty_Scaleform/0x009275F0_FUN_009275F0.cpp
// FUNCTION: 0x009275F0
void GFxEditTextCharacter::FUN_009275F0(const wchar_t *text, int count)
{
    if (unk9C->unk11C)
    {
        Owner *owner = unk9C->unk11C->unk1C;
        if (owner)
            owner->vtable->add(owner);
        if (!text)
        {
            text = *(const wchar_t **)&owner->unk1C;
            count = owner->unk1C.FUN_00985120();
        }
        else if (count == -1)
            count = FUN_0091F8A0(text);
        if (unk9C->unk110 && unk9C->unk10->FUN_009884B0() + count > unk9C->unk110)
        {
            unsigned limit = unk9C->unk110;
            count = limit - unk9C->unk10->FUN_009884B0();
        }
        unk9C->unk10->FUN_0098CD20(text, owner->unk38, count, 1, owner->unk10, *(int *)((char *)unk9C->unk10 + 0x20));
        owner->FUN_00998DD0(DAT_00ADEF14, -1);
        unsigned pos = owner->unk38 + count;
        owner->FUN_00998E30(pos);
        unk9C->unk11C->FUN_00999880(pos, 0);
        FUN_00927440();
        owner->vtable->release(owner, 0);
    }
}
