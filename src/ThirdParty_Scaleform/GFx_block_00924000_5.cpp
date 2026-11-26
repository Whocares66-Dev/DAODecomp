#include "gfx/GRefCount.h"
#include <stddef.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include <new>
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
#include "GFxLog.h"

inline void* operator new(size_t n) { return GMemory::Alloc(n); }

class GStream { public: char pad[0x15]; char unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34; void FUN_00915C40(int); };
struct Key { unsigned value; __forceinline Key(unsigned v) : value(v) {} __forceinline Key(const Key& k) : value(k.value) {} };
class ResourceTableOwner { public: void FUN_0091BB70(Key, GFxResource*); };
class GFxEditTextCharacterDef : public GFxResource { public: char pad[0x4c]; GFxEditTextCharacterDef() throw(); void FUN_009230A0(void*, unsigned); };
struct Context { char pad[0x1c]; char unk1C[0xc]; ResourceTableOwner* unk28; char pad2C[4]; GStream unk30; char pad68[0x2e4-0x68]; int unk2E4; char pad2E8[0x28]; GStream* unk310; };
void FUN_009105E0(char*, const char*, ...);
// Reads an edit text character definition and registers it.

struct RefData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct State { int unk0; RefData* unk4; void* unk8; };
struct Value { int unk0; RefData* unk4; void* unk8; Value(const Value&); };
struct Table { int count; unsigned mask; State entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_00925120(State*);
struct Span { const unsigned char* text; unsigned len; };
__forceinline Span GetHashData(RefData* p) { Span s; s.len = p->length & 0x7fffffff; s.text = p->text; return s; }
__forceinline unsigned Hash(RefData* p) { Span s = GetHashData(p); return FUN_0090F100(s.text, s.len, 0x1505); }
// Removes an entry matching a reference-counted string from the table.

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)
double FUN_00915B20(float value)
{
    float result = (float)(value / 20.0);
    return result;
}
int **__fastcall FUN_0090F280(int **);
struct FontHandle;
void __fastcall FUN_00924950(FontHandle *);
class SlotOwner;
struct ResourceSource
{
    int type;
    GFxResource *resource;
};
struct ResourceRef
{
    GFxResource *resource;
    SlotOwner *owner;
};
class SlotOwner
{
  public:
    ResourceRef *FUN_00922F10(ResourceRef *, ResourceSource *);
};
class GFxTextFormat
{
  public:
    void FUN_009A13C0();
    void FUN_009A0DC0(const char *, unsigned);
    void FUN_009A0E20(unsigned char);
    void FUN_009A0E80(unsigned char);
    void FUN_009A0DF0(FontHandle *);
    char pad0[0x20];
    int color;
    short unk24;
    unsigned short fontSize;
    short unk28, flags;
};
struct Font
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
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
    virtual const char *vf38();
    char pad[0x18];
    unsigned flags;
};
struct FontResource : public GFxResource
{
    Font *font;
};
struct Definition
{
    char pad0[0x10];
    ResourceSource source;
    unsigned id : 16;
    unsigned unk1A : 16;
    char pad1C[0x10];
    float size;
    int color;
    char pad34[4];
    float left, right, indent, leading;
    char *text;
    char pad4C[4];
    unsigned short flags;
    char pad52[2];
    int align;
};
class GFxTextParagraphFormat;
struct Object
{
    void FUN_009256D0(GFxTextFormat *, GFxTextParagraphFormat *);
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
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
    virtual GFxLog *vf8C();
    char pad4[0x10];
    unsigned short id;
    char pad16[0x82];
    Definition *def;
    char pad9C[4];
    SlotOwner *owner;
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    int unk10;
    short unk14, indent, leading;
    unsigned short leftMargin, rightMargin;
    int alignment, unk24;
    char unk28;
    unsigned short flags;
    void FUN_009A0650();
    void FUN_009A0320() throw();
    ~GFxTextParagraphFormat()
    {
        FUN_009A0320();
    }
};
struct FontHandle
{
    int refCount, unk4, unk8;
    int *unkC;
    float scale;
    FontResource *resource;
    int unk18;
    static void *operator new(unsigned n) throw()
    {
        return GMemory::Alloc(n);
    }
    __forceinline FontHandle(FontResource *r) throw() : refCount(1), unk4(0), unk8(0)
    {
        FUN_0090F280(&unkC);
        scale = 1.0f;
        r->AddRef();
        resource = r;
        unk18 = 0;
    }
};
// Applies a text definition's font, color, size and paragraph formatting.

// From src/ThirdParty_Scaleform/0x00924A40_FUN_00924A40.cpp
// FUNCTION: 0x00924A40
void __stdcall FUN_00924A40(Context* ctx, unsigned* arg) {
 GStream* s = ctx->unk310;
 if (!s) s = &ctx->unk30;
 s->unk15 = 0;
 if (s->unk2C - s->unk28 < 2) s->FUN_00915C40(2);
 unsigned short id = (s->unk34[s->unk28+1] << 8) | s->unk34[s->unk28];
 s->unk28 += 2;
 GFxEditTextCharacterDef* p = new GFxEditTextCharacterDef;
 FUN_009105E0(ctx->unk1C, "EditTextChar, id = %d\n", id);
 p->FUN_009230A0(ctx, *arg);
 if (!ctx->unk2E4) { ctx->unk28->FUN_0091BB70(Key(id), p); }
 if (p) p->Release();
}

// From src/ThirdParty_Scaleform/0x009252F0_FUN_009252F0.cpp
// FUNCTION: 0x009252F0
void __fastcall FUN_009252F0(Table** self, void*, RefData** key) {
    if (!*self) return;
    unsigned hash = Hash(*key);
    unsigned mask = (*self)->mask;
    unsigned current = mask & hash;
    State* entry = &(*self)->entries[current];
    if (entry->unk0 == -2) return;
    if ((Hash(entry->unk4) & mask) != current) return;
    unsigned index = current;
    unsigned previous = -1;
    do {
        RefData* textData = entry->unk4; Span span = GetHashData(textData); unsigned loopMask = (*self)->mask;
        if ((FUN_0090F100(span.text, span.len, 0x1505) & loopMask) == index && strcmp((const char*)entry->unk4->text, (const char*)(*key)->text) == 0) {
            if (index == current) {
                if (entry->unk0 != -1) {
                    State* next = &(*self)->entries[entry->unk0];
                    FUN_00925120(entry);
                    ((Value*)entry)->Value::Value(*(Value*)next);
                    entry = next;
                }
            } else {
                (*self)->entries[previous].unk0 = entry->unk0;
            }
            FUN_00925120(entry);
            --(*self)->count;
            return;
        }
        previous = current;
        current = entry->unk0;
        if (current == -1) return;
        entry = &(*self)->entries[current];
    } while (true);
}

// From src/ThirdParty_Scaleform/0x009256D0_FUN_009256D0.cpp
// FUNCTION: 0x009256D0
void Object::FUN_009256D0(GFxTextFormat *fields, GFxTextParagraphFormat *paragraph)
{
    fields->FUN_009A13C0();
    paragraph->FUN_009A0650();
    if (this->def->id)
    {
        ResourceRef ref;
        this->owner->FUN_00922F10(&ref, &this->def->source);
        if (!ref.resource)
        {
            GFxLog *log = this->vf8C();
            if (log)
            {
                log->AddRef();
                log->LogError("Error: Resource for font id = %d is not found in text field id = %d, def text = '%s'\n",
                    this->def->id, this->id, this->def->text + 12);
                log->Release();
            }
        }
        else if ((ref.resource->GetResourceTypeCode() & 0xff00) != 0x200)
        {
            GFxLog *log = this->vf8C();
            if (log)
            {
                log->AddRef();
                log->LogError("Error: Font id = %d is referring to non-font resource in text field id = %d, "
                             "def text = '%s'\n",
                             this->def->id, this->id, this->def->text + 12);
                log->Release();
            }
        }
        else
        {
            FontResource *resource = (FontResource *)ref.resource;
            if (resource == 0)
                goto format;
            Font **font = &resource->font;
            fields->FUN_009A0DC0((*font)->vf38(), -1);
            if (!((unsigned char)(this->def->flags >> 7) & 1))
            {
                fields->FUN_009A0E20(((*font)->flags >> 1) & 1);
                fields->FUN_009A0E80((*font)->flags & 1);
                if (!((this->def->flags >> 8) & 1) && ((unsigned char)(~((*font)->flags >> 6)) & 1))
                {
                    FontHandle *p = new FontHandle(resource);
                    fields->FUN_009A0DF0(p);
                    if (p)
                        FUN_00924950(p);
                }
            }
        }
        if (ref.resource)
            ref.resource->Release();
    }
format:
    unsigned size = (unsigned)this->def->size;
    unsigned short fontSize;
    if (size <= 0x10000)
        fontSize = (unsigned short)size;
    else
        fontSize = 0xffff;
    fields->fontSize = fontSize;
    fields->flags |= 8;
    fields->color = this->def->color;
    fields->flags |= 1;
    GFxTextParagraphFormat local;
    local.unk10 = 0;
    local.unk14 = 0;
    local.indent = 0;
    local.leading = 0;
    local.leftMargin = 0;
    local.rightMargin = 0;
    local.alignment = 0;
    local.unk24 = 0;
    local.unk28 = 0;
    local.flags = 0;
    switch (this->def->align)
    {
    case 0:
        paragraph->alignment = 0;
        paragraph->flags |= 1;
        break;
    case 1:
        paragraph->flags |= 1;
        paragraph->alignment = 1;
        break;
    case 2:
        paragraph->alignment = 3;
        paragraph->flags |= 1;
        break;
    case 3:
        paragraph->alignment = 2;
        paragraph->flags |= 1;
        break;
    }
    if ((unsigned char)(this->def->flags >> 9) & 1)
    {
        double value = FUN_00915B20(this->def->left);
        paragraph->flags |= 0x10;
        paragraph->leftMargin = value;
        double value2 = FUN_00915B20(this->def->right);
        paragraph->flags |= 0x20;
        paragraph->rightMargin = value2;
        paragraph->indent = (int)FUN_00915B20(this->def->indent);
        _WriteBarrier();
        paragraph->flags |= 4;
        paragraph->leading = (int)FUN_00915B20(this->def->leading);
        paragraph->flags |= 8;
    }
}
