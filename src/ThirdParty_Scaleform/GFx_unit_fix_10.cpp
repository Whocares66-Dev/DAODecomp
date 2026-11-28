#include <new>
#include <intrin.h>
#include "CSSStringBuilder.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"
#pragma intrinsic(_ReadWriteBarrier)
// From src/ThirdParty_Scaleform/0x009A1CB0_FUN_009A1CB0.cpp
struct GASStringContext;
struct FUN_009804B0Receiver
{
    RefObj *FUN_009804B0(const char *);
};
struct Context
{
    int pad[4];
    struct StringContext
    {
        int pad[0x22c / 4];
        FUN_009804B0Receiver strings;
    } unk10;
};
struct GASStringContext
{
    Context *context;
};
struct Object;
#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    union {
        double number;
        RefObj *ref;
        Object *object;
        bool boolean;
    } data;
    Value()
    {
    }
    Value(bool v)
    {
        type = 2;
        data.boolean = v;
    }
    Value(double v)
    {
        type = 3;
        data.number = v;
    }
    Value(RefObj *p)
    {
        type = 5;
        data.ref = p;
        ++p->refs;
    }
    __forceinline void cleanup()
    {
        if (type >= 5)
            FUN_00983360();
    }
    void FUN_00983360();
};
#pragma pack(pop)
struct ObjValue_9A1CB0 : Value
{
    ObjValue_9A1CB0 *FUN_00982B90(Object *);
};
struct Object
{
    bool FUN_00920270(GASStringContext *, const char *, const Value &);
    void FUN_009B67F0(int);
    void FUN_009B6000(int, Value *);
};
struct GFxTextParagraphFormat
{
    char pad[0x14];
    unsigned short blockIndent;
    short indent, leading;
    unsigned short leftMargin, rightMargin;
    int align;
    int unk24;
    unsigned char bullet;
    char pad29;
    unsigned short flags;
    __forceinline int Bullet() const
    {
        return bullet != 0;
    }
    GFxTextParagraphFormat &operator=(const GFxTextParagraphFormat &);
    unsigned *FUN_009A02D0(unsigned *);
};
struct GASArrayObject : Object
{
    GASArrayObject(GASStringContext *) throw();
};
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};
struct FUN_009A1CB0Owner
{
    char pad[0x10];
    Object object;
    char pad2[0x5c - 0x11];
    GFxTextParagraphFormat format;
    void FUN_009A1CB0(GASStringContext *, GFxTextParagraphFormat *);
};
// Copies format properties into the script object.
// FUNCTION: 0x009A1CB0
void FUN_009A1CB0Owner::FUN_009A1CB0(GASStringContext *arg, GFxTextParagraphFormat *fmt)
{
    unsigned mask = 0;
    struct PaddedValue : Value
    {
        int padding;
    };
    struct Temporaries
    {
        unsigned count;
        PaddedValue empty, block, leading, align, left, bullet, indent, loop, right;
        int padding;
        Value array;
    } t;
    t.count = 0;
    format = *fmt;
    t.empty.type = 1;
    if (fmt->flags & 1)
    {
        const char *text = "left";
        switch (fmt->align)
        {
        case 1:
            text = "right";
            break;
        case 2:
            text = "justify";
            break;
        case 3:
            text = "center";
            break;
        }
        Context *context = arg->context;
        Context::StringContext *base = &context->unk10;
        RefObj *ref = base->strings.FUN_009804B0(text);
        ++ref->refs;
        t.align.type = 5;
        t.align.data.ref = ref;
        ++ref->refs;
        object.FUN_00920270(arg, "align", t.align);
        t.align.cleanup();
        if (!--ref->refs)
            ref->FUN_009802B0();
    }
    else
        object.FUN_00920270(arg, "align", t.empty);
    {
        const Value *v;
        if ((unsigned char)(fmt->flags >> 7) & 1)
        {
            mask |= 1;
            unsigned bullet = fmt->Bullet();
            _ReadWriteBarrier();
            t.bullet.data.boolean = *(bool *)&bullet;
            t.bullet.type = 2;
            v = &t.bullet;
        }
        else
            v = &t.empty;
        object.FUN_00920270(arg, "bullet", *v);
        if (mask & 1)
        {
            mask &= ~1;
            t.bullet.cleanup();
        }
    }
    {
        const Value *v;
        if ((unsigned char)(fmt->flags >> 1) & 1)
        {
            t.count = fmt->blockIndent;
            mask |= 2;
            t.block.data.number = (double)(int)t.count;
            t.block.type = 3;
            v = &t.block;
        }
        else
            v = &t.empty;
        object.FUN_00920270(arg, "blockIndent", *v);
        if (mask & 2)
        {
            mask &= ~2;
            t.block.cleanup();
        }
    }
    {
        const Value *v;
        if ((unsigned char)(fmt->flags >> 2) & 1)
        {
            t.count = fmt->indent;
            mask |= 4;
            t.indent.data.number = (double)(int)t.count;
            t.indent.type = 3;
            v = &t.indent;
        }
        else
            v = &t.empty;
        object.FUN_00920270(arg, "indent", *v);
        if (mask & 4)
        {
            mask &= ~4;
            t.indent.cleanup();
        }
    }
    {
        const Value *v;
        if ((unsigned char)(fmt->flags >> 3) & 1)
        {
            t.count = fmt->leading;
            mask |= 8;
            t.leading.data.number = (double)(int)t.count;
            t.leading.type = 3;
            v = &t.leading;
        }
        else
            v = &t.empty;
        object.FUN_00920270(arg, "leading", *v);
        if (mask & 8)
        {
            mask &= ~8;
            t.leading.cleanup();
        }
    }
    {
        const Value *v;
        if ((unsigned char)(fmt->flags >> 4) & 1)
        {
            t.count = fmt->leftMargin;
            mask |= 16;
            t.left.data.number = (double)(int)t.count;
            t.left.type = 3;
            v = &t.left;
        }
        else
            v = &t.empty;
        object.FUN_00920270(arg, "leftMargin", *v);
        if (mask & 16)
        {
            mask &= ~16;
            t.left.cleanup();
        }
    }
    {
        const Value *v;
        if ((unsigned char)(fmt->flags >> 5) & 1)
        {
            t.count = fmt->rightMargin;
            mask |= 32;
            t.right.data.number = (double)(int)t.count;
            t.right.type = 3;
            v = &t.right;
        }
        else
            v = &t.empty;
        object.FUN_00920270(arg, "rightMargin", *v);
        if (mask & 32)
        {
            t.right.cleanup();
        }
    }
    if ((unsigned char)(fmt->flags >> 6) & 1)
    {
        t.count = 0;
        unsigned *__restrict values = fmt->FUN_009A02D0(&t.count);
        void *mem = GMemory::Alloc(0x48);
        if (mem)
        {
            ((int *)mem)[1] = 0x56471e89;
            ((int *)mem)[2] = 0x9fe1234a;
        }
        GASArrayObject *arr = mem ? new (mem) GASArrayObject(arg) : 0;
        arr->FUN_009B67F0(t.count);
        for (unsigned i = 0; i < t.count; ++i)
        {
            t.loop.type = 3;
            t.loop.data.number = (double)values[i];
            arr->FUN_009B6000(i, &t.loop);
            t.loop.cleanup();
        }
        object.FUN_00920270(arg, "tabStops", *(ObjValue_9A1CB0 *)((ObjValue_9A1CB0 *)&t.array)->FUN_00982B90(arr));
        t.array.cleanup();
        if (arr)
            (*(Dispatch **)((char *)arr + 8))->release(arr, 0);
    }
    else
        object.FUN_00920270(arg, "tabStops", t.empty);
    t.empty.cleanup();
}

// From src/ThirdParty_Scaleform/0x009AD560_GASStyleSheetProto_setStyle.cpp
// Preserve the separate cleanup boundaries present in the original.
class VisitInterface
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void vf10(void *, GASObjectInterface::MemberVisitor *, int);
};
class GASStyleSheetProto
{
  public:
    static void setStyle(void *);
};
class GASFnCall
{
  public:
    bool CheckThisPtr(int);
    void ThisPtrError(const char *, int, int);
};
extern const char DAT_00B50920[];

class GASObject;
class StyleValue
{
  public:
    unsigned char type;
    int data[3];
    GASObject *FUN_00983120(GASEnvironment *);
};
class StyleState
{
  public:
    StyleValue *FUN_00983430(unsigned);
};
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
};
class GASStyleSheetObject : public GASObject
{
};
struct Args
{
    int pad;
    StyleValue *result;
    GASObjectInterface *object;
    int padC[3];
    GASEnvironment *env;
    int count;
};
struct Owner
{
    void FUN_009ABE90(int, const char *, unsigned);
    char FUN_009AC050(int, int);
};
struct RefPtr
{
    int *p;
    void Release();
    void FUN_0090F450(int);
    void FUN_0090F610(const char *, int);
};
int **__fastcall FUN_0090F280(int **);
// FUNCTION: 0x009AD560
void GASStyleSheetProto::setStyle(void *self)
{
    Args *a = (Args *)self;
    if (!((GASFnCall *)self)->CheckThisPtr(0x1f))
    {
        ((GASFnCall *)self)->ThisPtrError(DAT_00B50920, 0, 0);
        return;
    }
    GASObjectInterface *b = a->object;
    GASStyleSheetObject *d;
    struct
    {
        RefPtr text;
        RefObj *str;
        int visitorStorage[3];
    } local;
    if (!b)
        return;
    d = static_cast<GASStyleSheetObject *>(b);
    if (!d || a->count < 1)
        goto done;
    if (a->count < 2 || ((StyleState *)self)->FUN_00983430(1)->type == 1)
        goto removeStyle;
    {
        ((GASValue *)((StyleState *)self)->FUN_00983430(0))->FUN_00983980((TextRef *)&local.str, a->env, -1);
        GASObject *obj = ((StyleState *)self)->FUN_00983430(1)->FUN_00983120(a->env);
        if (obj)
        {
            RefPtr &text = local.text;
            FUN_0090F280(&text.p);
            text.FUN_0090F610(local.str->text, -1);
            text.FUN_0090F450('{');

            CSSStringBuilder &visitor = *new (local.visitorStorage) CSSStringBuilder;
            GASEnvironment *env = a->env;
            visitor.env = env;
            visitor.out = (RCPtr *)&text;
            GASObjectInterface *iface = static_cast<GASObjectInterface *>(obj);
            ((VisitInterface *)iface)->vf10((void *)((char *)env + 0x78), &visitor, 0);
            text.FUN_0090F450('}');
            ((Owner *)((char *)d + 0x30))->FUN_009AC050((int)(text.p + 3), *text.p & 0x7fffffff);
            visitor.CSSStringBuilder::~CSSStringBuilder();
            text.Release();
            RefObj *objstr = local.str;
            objstr->refs--;
            int *refs = &objstr->refs;
            if (*refs == 0)
            {
                objstr->FUN_009802B0();
                _ReadWriteBarrier();
            }
            goto done;
        }
        RefObj *objstr = local.str;
        objstr->refs--;
        int *refs = &objstr->refs;
        if (*refs == 0)
        {
            objstr->FUN_009802B0();
            _ReadWriteBarrier();
        }
    }
done:
    _ReadWriteBarrier();
    return;
removeStyle: {
    ((GASValue *)((StyleState *)self)->FUN_00983430(0))->FUN_00983980((TextRef *)&local.str, a->env, -1);
    if (((unsigned *)local.str)[5] > 0)
    {
        if (*local.str->text == '.')
            ((Owner *)((char *)d + 0x30))->FUN_009ABE90(1, local.str->text, -1);
        else
            ((Owner *)((char *)d + 0x30))->FUN_009ABE90(0, local.str->text, -1);
    }
    RefObj *objstr = local.str;
    objstr->refs--;
    int *refs = &objstr->refs;
    if (*refs == 0)
        objstr->FUN_009802B0();
}
}
