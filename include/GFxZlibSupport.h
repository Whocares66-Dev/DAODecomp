#pragma once

#include <new>

struct GFxStream { char pad[0x15]; unsigned char unk15; char pad16[0x12]; int unk28; int unk2C; int unk30; unsigned char* unk34; };

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl { public: GRefCountBase(); };
class GFxState : public GRefCountBase<GFxState> {
public:
    virtual ~GFxState() throw();
    int unk10;
};
class GFxZlibSupportBase : public GFxState { public: GFxZlibSupportBase(); };
class GFxZlibSupport : public GFxZlibSupportBase {
public:
    virtual void* vfunction2(int arg);
    virtual void FUN_0090CDE0(GFxStream*, unsigned char*, unsigned);
};


