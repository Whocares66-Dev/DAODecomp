#pragma once
#include <windows.h>
#include "GRefCountBaseImpl.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxMovieDefImpl;
class GFxFontManagerStates;
struct Ref { void FUN_00924950(); };
struct RefCounted { int unk0, unk4; volatile LONG unk8; };
struct Embedded {
    volatile int unk0;
    GFxMovieDefImpl* volatile unk4;
    int unk8;
    GFxFontManagerStates* unkC;
    void FUN_0099E960();
};
struct FontData {
    int* shared;
    float scale;
    int mode;
};

class GFxFontManager : public GRefCountBase<GFxFontManager> {
public:
    virtual ~GFxFontManager() throw();
    GFxFontManager(GFxMovieDefImpl* movie, GFxFontManagerStates* states) throw();
    void FUN_0099FD60();
    Embedded unk10;
    Ref* unk20;
    FontData data;
    Ref* unk30;
};
