#pragma once
#include "GFxLogBase.h"
#include "GRefCountBaseImpl.h"


template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxFileConstants {};

class GFxSharedState : public GFxFileConstants {
public:
    virtual void* GetState() { return 0; }
    virtual ~GFxSharedState() throw() {}
    virtual void FUN_0090C2C0(int, void*);
    virtual int FUN_0090C2E0(int);
    virtual void FUN_0090C300();

};

class GFxLoaderImpl : public GRefCountBase<GFxLoaderImpl>, public GFxSharedState, public GFxLogBase<GFxLoaderImpl> {
public:
    void*** unk1C;
    void*** unk20;
    int unk24;
    int unk28;
    int unk2C;
    virtual void* GetState();
    virtual ~GFxLoaderImpl() throw();
};

