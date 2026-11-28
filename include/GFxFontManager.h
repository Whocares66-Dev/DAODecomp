#pragma once
#include "GRefCountBase.h"
#include <windows.h>

#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

class GFxMovieDefImpl;
class GFxFontManagerStates;
struct Ref
{
    void FUN_00924950();
};
struct RefCounted
{
    int unk0, unk4;
    volatile LONG unk8;
};
struct Embedded
{
    volatile int unk0;
    GFxMovieDefImpl *volatile unk4;
    int unk8;
    GFxFontManagerStates *unkC;
    void FUN_0099E960();
};
struct FontData
{
    int *shared;
    float scale;
    int mode;
};

class GFxFontManager : public GRefCountBase<GFxFontManager>
{
  public:
    virtual ~GFxFontManager() throw();
    GFxFontManager(GFxMovieDefImpl *movie, GFxFontManagerStates *states) throw();
    void FUN_0099FD60();
    Embedded unk10;
    Ref *unk20;
    FontData data;
    Ref *unk30;
};
