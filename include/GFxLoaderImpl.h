#pragma once

class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxFileConstants {};
class GFxLogConstants {};
class GFxSharedState : public GFxFileConstants {
public:
    virtual void* GetState() { return 0; }
    virtual ~GFxSharedState() throw() {}
    virtual void FUN_0090C2C0(int, void*);
    virtual int FUN_0090C2E0(int);
    virtual void FUN_0090C300();

};
template<class T> class GFxLogBase : public GFxLogConstants {
public:
    virtual ~GFxLogBase() throw() {}
    virtual bool vf04() { return true; }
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

