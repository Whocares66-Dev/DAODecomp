#pragma once
#include "GRefCountBase.h"
#include "GFxTextFilter.h"
#include "GRefCountImpl.h"
struct Ref;
struct EntryArray
{
    int **data;
    unsigned size;
};
struct Obj : EntryArray
{
    Obj();
    void FUN_009B28A0();
    void FUN_009B2970();
    __forceinline ~Obj()
    {
        FUN_009B2970();
    }
    char pad[0xe4];
};
struct Ptr
{
    GRefCountBaseImpl *p;
    __forceinline Ptr() : p(0)
    {
    }
    __forceinline explicit Ptr(GRefCountBaseImpl *value)
    {
        if (value)
            value->pRefCountImpl->pAddRef(value);
        p = value;
    }
    __forceinline ~Ptr()
    {
        if (p)
            p->pRefCountImpl->pRelease(p, 0);
    }
};
struct Item
{
    void *data;
    void FUN_009244B0(int);
};
class GFxTextDocView : public GRefCountBase<GFxTextDocView>
{
  public:
    class DocumentText;
    GFxTextDocView(Ref *text, Ref *font, Ref *log) throw();
    virtual ~GFxTextDocView() throw();
    virtual void vfunction2(unsigned flags);
    virtual void FUN_009910E0(int *arg);
    Ptr p10, p14, p18;
    char *p1c;
    Item *p20;
    char pad24[8];
    Obj unk2C;
    short unk118;
    Ptr p11c;
    GFxTextFilter filter;
    Ptr p144;
    char pad148[6];
    unsigned char unk14E;
};
