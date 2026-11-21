#pragma once
#include <windows.h>
class GFxResource { public: void Release(); };
struct RefData { int unk0, unk4; LONG refs; };
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int unk4;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxTask : public GRefCountBase<GFxTask> {
public:
    virtual ~GFxTask();
    GFxTask();
    virtual void FUN_009521F0() = 0;
    virtual void vf08();
    int unk8, unkC, unk10, unk14;
};
class GFxMoviePreloadTask : public GFxTask {
public:
    virtual ~GFxMoviePreloadTask();
    virtual void FUN_009521F0();
    void* unk18;
    void* unk1C;
    RefData* unk20;
    RefData* unk24;
    RefData* unk28;
    GFxResource* unk2C;
    LONG unk30;
};

