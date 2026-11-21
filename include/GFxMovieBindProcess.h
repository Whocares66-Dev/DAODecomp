#pragma once

class FUN_009173F0_owner;
typedef FUN_009173F0_owner Ref;
struct RefVtable { void (__fastcall *addRef)(Ref*); };
struct Resource {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual unsigned f38() throw();
};
class FUN_009173F0_owner {
public:
    int pad[2];
    union { RefVtable* vt; void** unk8; };
    int padC;
    Resource* resource;
    char pad14[0x58];
    volatile int unk6C;
    char pad70[0x28];
    unsigned char flag;
    void FUN_009173F0(int);
};
struct Input { int pad[7]; Ref* ref; };
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int pad[3];
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxTask : public GRefCountBase<GFxTask> {
public:
    virtual ~GFxTask() throw();
    virtual void FUN_0091D2B0();
    virtual void vfunction3(char);
    int padTask[2];
};
class GFxLoaderTask : public GFxTask {
public:
    GFxLoaderTask(int, int) throw();
    virtual ~GFxLoaderTask() throw();
    int padLoader;
};
class GFxMovieBindProcess : public GFxLoaderTask {
public:
    GFxMovieBindProcess(int, Input*, int) throw();
    virtual ~GFxMovieBindProcess() throw();
    virtual void vfunction3(char param);
    int FUN_0091C8D0();
    virtual void FUN_0091D2B0();
    int unk1C, unk20;
    union { Ref* volatile unk24; FUN_009173F0_owner* task; };
    Resource* unk28;
    bool unk2C;
    int unk30;
};

