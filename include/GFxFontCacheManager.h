#pragma once

#include <windows.h>

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int mode);
};

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

class GFxState : public GRefCountBase<GFxState> {
public:
    int unk10;
    virtual ~GFxState() {}
    __forceinline GFxState(int stateType) throw() { unk10 = stateType; SetRefCountMode(1); }
};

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
