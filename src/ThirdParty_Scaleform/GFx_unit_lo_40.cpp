struct Rect
{
    float x1, y1, x2, y2;
};
struct Record
{
    char pad[0x44];
    unsigned char flags;
    char tail[3];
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
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual Rect *vfunction74(Rect *, void *, unsigned);
    char pad[0x94];
    Data *data;
    Rect FUN_00971870(void *, int);
};
// Combines bounds of button records matching the requested state.
// From src/ThirdParty_Scaleform/0x00971870_FUN_00971870.cpp
// FUNCTION: 0x00971870
Rect GFxButtonCharacter::FUN_00971870(void *arg, int state)
{
    Rect result = {0.0f, 0.0f, 0.0f, 0.0f};
    for (unsigned i = 0; i < data->count; ++i)
    {
        Record *rec = &data->records[i];
        if ((state == 3 && (rec->flags & 1)) || (state == 2 && (rec->flags & 2)) || (state == 1 && (rec->flags & 4)) ||
            (state == 0 && (rec->flags & 8)))
        {
            Rect tmp;
            Rect *ptr = vfunction74(&tmp, arg, i);
            Rect r;
            r.x1 = ptr->x1;
            r.y1 = ptr->y1;
            r.x2 = ptr->x2;
            r.y2 = ptr->y2;
            if (r.x2 != r.x1 || r.y2 != r.y1)
            {
                if (result.x2 == result.x1 && result.y2 == result.y1)
                {
                    result.x1 = r.x1;
                    result.y1 = r.y1;
                    result.x2 = r.x2;
                    result.y2 = r.y2;
                }
                else
                {
                    Rect merged;
                    merged.x1 = result.x1 > r.x1 ? r.x1 : result.x1;
                    merged.x2 = r.x2 < result.x2 ? result.x2 : r.x2;
                    merged.y1 = result.y1 > r.y1 ? r.y1 : result.y1;
                    merged.y2 = r.y2 < result.y2 ? result.y2 : r.y2;
                    result.x1 = merged.x1;
                    result.y1 = merged.y1;
                    result.x2 = merged.x2;
                    result.y2 = merged.y2;
                }
            }
        }
    }
    return result;
}

struct Out0097DB20
{
    unsigned int unk0;
    unsigned char unk4;
    unsigned char unk5;
    unsigned char pad6[2];
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct This0097DB20
{
    int pad0[0x9f4 / 4];
    unsigned int unk9F4;
    unsigned char unk9F8;
    unsigned char unk9F9;
    unsigned char pad9FA[2];
    float unk9FC;
    float unkA00;
    float unkA04;
    float unkA08;
    float unkA0C;
    float unkA10;
    void FUN_0097DB20(Out0097DB20 *out);
};

// Copies a packed flag and six floats from the object into the caller's
// From src/ThirdParty_Scaleform/0x0097DB20_FUN_0097DB20.cpp
// output.\n// FUNCTION: 0x0097DB20
void This0097DB20::FUN_0097DB20(Out0097DB20 *out)
{
    out->unk0 = unk9F4;
    out->unk4 = unk9F8;
    out->unk5 = unk9F9;
    float temp = unkA00;
    out->unk8 = unk9FC;
    out->unkC = temp;
    temp = unkA08;
    out->unk10 = unkA04;
    out->unk14 = temp;
    temp = unkA10;
    out->unk18 = unkA0C;
    out->unk1C = temp;
}

#include "gfx/GRefCount.h"
#include <GRefCountBaseImpl.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

struct GFxASCharacter;

struct GASStringNode
{
    int pad0[3];
    int refs;
    void FUN_009802B0();
};

struct Result
{
    int refs;
    GFxASCharacter *character;
    GASStringNode *item;
    GASStringNode *ref;
    Result *FUN_0097B880(GASStringNode **source, GRefCountBaseImpl *parent, GFxASCharacter *character);
    void FUN_0097B320();
};

struct GFxMovieRoot
{
    GASStringNode **FUN_0094E0C0(GASStringNode **out);
};

struct Owner
{
    int pad0[0x78 / 4];
    struct NameData
    {
        int pad0[0x10 / 4];
        GASStringNode *item;
    } *unk78;
};

// A matched caller at 0x0097DF50 identifies this class as GFxASCharacter.
struct GFxCharacter
{
    virtual ~GFxCharacter();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual GFxMovieRoot *vfunction17();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual Owner *f22();

    int pad4[0x20 / 4];
    GRefCountBaseImpl *unk24;
    int pad28[0x44 / 4];
};
struct GFxASCharacter : GFxCharacter, GASObjectInterface
{
    int unk74;
    Result *unk78;
    int pad7C[0x14c / 4];
    unsigned char unk1C8;

    Result *GetCharacterHandle();
};

// Creates and caches a reference-counted character handle using its owner's
// name or a generated instance name.
// From src/ThirdParty_Scaleform/0x0097DC20_FUN_0097DC20.cpp
// FUNCTION: 0x0097DC20
Result *GFxASCharacter::GetCharacterHandle()
{
    GASStringNode *name;
    GASStringNode **source = &name;
    if (!unk78)
    {
        // This slot returns a character kind; the shared header currently declares
        // it void.
        typedef int(__thiscall * GetCharacterKind)(GASObjectInterface *);
        GASObjectInterface *object = this;
        if ((*reinterpret_cast<GetCharacterKind **>(object))[2](object) == 2 && (unk1C8 & 4))
        {
            Result *storage = static_cast<Result *>(GMemory::Alloc(sizeof(Result)));
            Result *handle;
            if (storage)
            {
                Owner *owner = f22();
                Owner::NameData *data = owner->unk78;
                handle = storage->FUN_0097B880(&data->item, 0, 0);
            }
            else
            {
                handle = 0;
            }

            Result *old = unk78;
            if (old && --old->refs <= 0)
            {
                old->FUN_0097B320();
                GMemory::Free(old);
            }
            unk78 = handle;
            return handle;
        }

        vfunction17()->FUN_0094E0C0(source);
        Result *storage = static_cast<Result *>(GMemory::Alloc(sizeof(Result)));
        Result *handle = storage ? storage->FUN_0097B880(source, unk24, this) : 0;
        Result *old = unk78;
        if (old && --old->refs <= 0)
        {
            old->FUN_0097B320();
            GMemory::Free(old);
        }
        GASStringNode *node = name;
        unk78 = handle;
        if (--node->refs == 0)
            node->FUN_009802B0();
    }
    return unk78;
}

struct Entry
{
    int key;
    int unk4;
    int unk8;
};
struct Key
{
    int unk0;
    int unk4;
};
int __cdecl FUN_00985740(int, int, int);
__forceinline int compare(Entry *e, Key *k)
{
    return -FUN_00985740(k->unk0, e->key, k->unk4);
}
// Searches sorted entries for a matching key.
// From src/ThirdParty_Scaleform/0x009869D0_FUN_009869D0.cpp
// FUNCTION: 0x009869D0
int FUN_009869D0(Entry **entries, int count, Key *key)
{
    int low = 0;
    int high = count - 1;
    if (high > 0)
    {
        do
        {
            if (high == -1)
                break;
            int mid = (high + low) / 2;
            int result = compare(&(*entries)[mid], key);
            if (result == 0)
                return mid;
            if (result < 0)
                low = mid + 1;
            else
                high = mid - 1;
        } while (low < high);
    }
    if (low == high && compare(&(*entries)[low], key) == 0)
        return low;
    return -1;
}

#include "GRefCountBaseImpl.h"

// VC8 SDK and CRT declare different signatures for these intrinsics.
#define _interlockedbittestandset crt_interlockedbittestandset
#define _interlockedbittestandreset crt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <new>
struct RefOps
{
    void(__thiscall *addRef)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
};
struct Value
{
    Value(const Value &);
    int next;
    unsigned bucket;
    GFxTextParagraphFormat *format;
};
struct Table
{
    unsigned count, mask;
    Value entries[1];
};
Value *__fastcall FUN_009869A0(Value *, void *, const Value *);
struct TableRef
{
    Table *p;
    void FUN_00989D30(unsigned);
    void FUN_0098AD90(GFxTextParagraphFormat *const *, unsigned);
};
// Inserts a text format into the hash table, relocating a displaced entry when
// needed.
// From src/ThirdParty_Scaleform/0x0098AD90_FUN_0098AD90.cpp
// FUNCTION: 0x0098AD90
void TableRef::FUN_0098AD90(GFxTextParagraphFormat *const *value, unsigned hash)
{
    if (!p)
        FUN_00989D30(8);
    else if (p->count * 5 > p->mask * 4 + 4)
        FUN_00989D30(p->mask * 2 + 2);
    hash &= p->mask;
    ++p->count;
    Value *entry = &p->entries[hash];
    if (entry->next == -2)
    {
        entry->next = -1;
        if (*value)
            (*value)->AddRef();
        entry->format = *value;
        _ReadWriteBarrier();
        entry->bucket = hash;
        return;
    }
    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & p->mask;
    } while (p->entries[freeIndex].next != -2);
    Value *freeEntry = &p->entries[freeIndex];
    unsigned oldBucket = entry->bucket;
    if (oldBucket == hash)
    {
        if (freeEntry)
            freeEntry->Value::Value(*entry);
        GFxTextParagraphFormat *v = *value;
        if (v)
            v->AddRef();
        if (entry->format)
            entry->format->Release();
        entry->format = v;
        entry->next = freeIndex;
        entry->bucket = hash;
    }
    else
    {
        Value *prev = &p->entries[oldBucket];
        while (prev->next != hash)
            prev = &p->entries[prev->next];
        if (freeEntry)
            freeEntry->Value::Value(*entry);
        prev->next = freeIndex;
        GFxTextParagraphFormat *v = *value;
        if (v)
            v->AddRef();
        if (entry->format)
            entry->format->Release();
        entry->format = v;
        _ReadWriteBarrier();
        entry->bucket = hash;
        entry->next = -1;
    }
}
