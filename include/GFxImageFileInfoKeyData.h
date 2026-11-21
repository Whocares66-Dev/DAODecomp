#pragma once

#include <intrin.h>

class GRefCountBaseImpl { public:
    GRefCountBaseImpl();
    bool SetRefCountMode(unsigned int) throw();
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl { public: virtual ~GRefCountBase() throw(); };

struct RefOps { void (__fastcall *add)(void*); void (__fastcall *release)(void*, int); };

struct Ref { int unk0, unk4; RefOps* ops; };

class GFxImageFileInfoKeyData : public GRefCountBase<GFxImageFileInfoKeyData> {
public:
    GFxImageFileInfoKeyData(Ref*, Ref*, Ref*) throw();
    virtual ~GFxImageFileInfoKeyData() throw();
    Ref *unk10, *unk14, *unk18;
};



