#pragma once
#include "GRefCountBase.h"

#include "dao_vc8_intrin.h"

struct RefOps
{
    void(__fastcall *add)(void *);
    void(__fastcall *release)(void *, int);
};

struct Ref
{
    int unk0, unk4;
    RefOps *ops;
};

class GFxImageFileInfoKeyData : public GRefCountBase<GFxImageFileInfoKeyData>
{
  public:
    GFxImageFileInfoKeyData(Ref *, Ref *, Ref *) throw();
    virtual inline ~GFxImageFileInfoKeyData() throw();
    Ref *unk10, *unk14, *unk18;
};
