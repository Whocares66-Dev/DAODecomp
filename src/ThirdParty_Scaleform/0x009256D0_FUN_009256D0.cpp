#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
#include <new>
extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
double FUN_00915B20(float value)
{
    float result = (float)(value / 20.0);
    return result;
}
void FUN_0090C4A0(char *, const char *, ...);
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
struct Log
{
    char pad[8];
    void **callbacks;
    char padC[8];
    char context;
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
    virtual Log *vf8C();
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
typedef void(__thiscall *LogStart)(Log *);
typedef void(__fastcall *LogEnd)(Log *, int);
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
        ((GRefCountBaseImpl *)r)->AddRef();
        resource = r;
        unk18 = 0;
    }
};
// Applies a text definition's font, color, size and paragraph formatting.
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
            Log *log = this->vf8C();
            if (log)
            {
                ((LogStart)log->callbacks[0])(log);
                FUN_0090C4A0(
                    &log->context,
                    "Error: Resource for font id = %d is not found in text field id = %d, def text = '%s'\n",
                    this->def->id, this->id, this->def->text + 12);
                ((LogEnd)log->callbacks[1])(log, 0);
            }
        }
        else if ((ref.resource->vf08() & 0xff00) != 0x200)
        {
            Log *log = this->vf8C();
            if (log)
            {
                ((LogStart)log->callbacks[0])(log);
                FUN_0090C4A0(&log->context,
                             "Error: Font id = %d is referring to non-font resource in text field id = %d, "
                             "def text = '%s'\n",
                             this->def->id, this->id, this->def->text + 12);
                ((LogEnd)log->callbacks[1])(log, 0);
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
