// best attempt, score 61 (0 = match), openai:gpt-6.1-terra: Score 61, exact
// size and +0x0000–0x0105 match; remaining +0x0106–0x0181 reload order and
// eax/ecx allocation for capacity flags. Matched inline destructors with
// explicit qualified calls, local image pointer, exchange-add minus one and
// barriers; tried helper argument order and volatile reload. Best saved
// candidate.
#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
struct Holder
{
    void Release();
};
struct ScaleformWrapper
{
    void FUN_0099ED30(int);
};
struct StringData
{
    int pad0, pad4;
    volatile LONG refs;
};
struct ImageDesc
{
    int refs;
    ScaleformWrapper *wrapper;
    int unk8;
    StringData *str;
    int unk10;
    GFxResource *res14;
    GFxResource *res18;
};
struct Callback
{
    int pad0, pad4;
    struct VTable
    {
        void *p;
        void(__fastcall *release)(Callback *, int);
    } *vt;
};
struct GFxTextFormat : GRefCountBaseImpl
{
    StringData *str10;
    StringData *str14;
    Callback *callback;
    ImageDesc *image;
    int unk20;
    short unk24, unk26;
    char unk28, pad29;
    short unk2a;
    virtual __forceinline ~GFxTextFormat() throw()
    {
        _ReadWriteBarrier();
        ImageDesc *img = image;
        if (img && --img->refs == 0)
        {
            if (img->wrapper)
                img->wrapper->FUN_0099ED30((int)img);
            if (img->res18)
                img->res18->Release();
            if (img->res14)
                img->res14->Release();
            StringData *p = img->str;
            if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
                GMemory::Free(p);
            GMemory::Free(img);
        }
        if (callback)
            callback->vt->release(callback, 0);
        StringData *p = str14;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
        p = str10;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
};
struct GFxTextParagraphFormat : GRefCountBaseImpl
{
    int unk10;
    short unk14, unk16, unk18, unk1a, unk1c, pad1e;
    int unk20, unk24;
    char unk28, pad29;
    short unk2a;
    virtual ~GFxTextParagraphFormat() throw()
    {
        ((Holder *)this)->Release();
    }
};
struct Layout
{
    int unk0, unk4, unk8, unkc;
    GFxTextFormat text;
    GFxTextParagraphFormat paragraph;
};
Layout *__fastcall FUN_00989B40(Layout *);
class FUN_00986080_Class
{
  public:
    Layout *data;
    unsigned unk4, unk8;
    void FUN_00986080(unsigned);
    void FUN_0098B040(unsigned);
    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned mode = unk8 >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
            {
                if (requested < (unk8 & 0x3fffffff))
                    return;
            }
            if (mode & 1)
                return;
        }
        static_cast<volatile unsigned &>(unk8) = unk8 & 0xc0000000;
        Layout *ptr = static_cast<Layout *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
    __forceinline void ResizeCapacity(unsigned count)
    {
        unsigned cap = unk8 & 0x3fffffff;
        if (count == 0)
        {
            ReserveZero(count);
        }
        else if (unk4 > cap || unk4 <= (cap >> 1))
        {
            FUN_00986080((unk4 >> 2) + unk4);
        }
    }
    __forceinline void Destroy(unsigned start, unsigned end)
    {
        for (unsigned i = start; i < end; ++i)
        {
            Layout *p = data + i;
            p->paragraph.GFxTextParagraphFormat::~GFxTextParagraphFormat();
            p->text.GFxTextFormat::~GFxTextFormat();
        }
    }
};
// Resizes an array of text layout records, destroying or initializing elements.
// FUNCTION: 0x0098B040
void FUN_00986080_Class::FUN_0098B040(unsigned count)
{
    unsigned old = unk4;
    unk4 = count;
    if (count < old)
        Destroy(count, old);
    ResizeCapacity(count);
    _ReadWriteBarrier();
    if (old < count)
    {
        for (unsigned i = old; i < count; ++i)
        {
            Layout *p = data + i;
            if (p)
                FUN_00989B40(p);
        }
    }
}
