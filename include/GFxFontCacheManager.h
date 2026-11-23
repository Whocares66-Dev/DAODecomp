#pragma once
#define DAO_GFX_STATE_INLINE_CONSTRUCTOR
#define DAO_GFX_STATE_INLINE_DESTRUCTOR
#include "GFxState.h"

#include <windows.h>

namespace GFxFontCacheManagerImpl {
struct RenEventHandler { RenEventHandler() throw(); };
}

struct FontCacheParams {
    int a, b, c, d, e, f, g;
    FontCacheParams() : a(0x400), b(0x400), c(1), d(0x30), e(2), f(0x100), g(0x200) {}
};

class GFxFontResource { public: class DisposeHandler { public: ~DisposeHandler() throw(); }; };

class GFxFontCacheManager : public GFxState {
public:
    virtual ~GFxFontCacheManager();  // slot 0, 0x009778D0
    GFxFontCacheManager(char flag);
    void FUN_00972E80(const FontCacheParams* p) throw();
    FontCacheParams params;
    char unk30;
    float unk34;
    int unk38, unk3C;
    float unk40, unk44;
    int unk48;
    union { GFxFontCacheManagerImpl::RenEventHandler* unk4C; GFxFontResource::DisposeHandler* handler; };
};
