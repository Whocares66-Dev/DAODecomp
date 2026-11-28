#pragma once
#include "GRefCountBase.h"

#include <windows.h>

struct RCPtr
{
    int *p;
    void Assign(const RCPtr &);
};

struct Ref
{
    int unk0, unk4;
    struct VTable
    {
        void(__thiscall *add)(Ref *);
        void(__fastcall *release)(Ref *, int);
    } *vt;
};

class GFxSystemFontResourceKey : public GRefCountBase<GFxSystemFontResourceKey>
{
  public:
    GFxSystemFontResourceKey(char *, unsigned, Ref *) throw();
    virtual ~GFxSystemFontResourceKey() throw();
    Ref *unk10;
    RCPtr unk14;
    int unk18;
};
