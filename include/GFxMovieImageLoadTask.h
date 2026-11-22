#pragma once
#include <new>
#include "GFxResource.h"

struct Log;
struct JPEG;
struct PNG;
class GRefCountBaseImpl {
public:
 virtual ~GRefCountBaseImpl() throw();
 void AddRef() throw();
 int unk4;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxTask : public GRefCountBase<GFxTask> {
public:
 virtual ~GFxTask() throw();
 virtual void FUN_00914440() = 0;
 virtual void vf08(void*) {}
 int unk8, unkC, unk10, unk14;
};

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
};

struct File {
    virtual void f0();
    virtual const char* f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual int f6();
};

struct Image {
    struct RefOps {
        void (__thiscall *addRef)(Image*);
        void (__fastcall *release)(Image*, int);
    };
    int unk0, unk4;
    RefOps* unk8;
};

struct GFxImageResource : GFxResource {
    Image* unkC;
    int unk10, unk14, unk18;
    GFxImageResource(Image*, int) throw();
};

struct ImageRequest {
    int type, unk4, unk8;
    Image* decoded;
    int unk10;
    GRefCountBaseImpl* unk14;
    Log* log;
    JPEG* jpeg;
    PNG* png;
    bool flag;
};

struct GFxImageCreator {
    virtual void f0();
    virtual Image* load(ImageRequest*);
};

struct GFxLoadStates {
    char pad0[0x10];
    struct {
        char pad0[0x18];
        GFxImageCreator* creator;
    } *unk10;
    Log* log;
    int unk18, unk1C;
    GRefCountBaseImpl* unk20;
    int unk24;
    GRefCountBaseImpl* unk28;
    JPEG* jpeg;
    int unk30;
    PNG* png;
    int unk38, unk3C, unk40;
    bool unk44;
};

struct GFxMovieDataDef { struct LoadTaskData {
    char pad0[0x24]; int unk24;
    void FUN_0091C750(int, GFxResource*, int);
}; };

struct FUN_009173F0_owner {
    void FUN_009173F0(int);
    void FUN_00918B60(long, int);
};

template<class T> struct Ptr {
    T* p;
    __forceinline T* operator->() const { return p; }
    __forceinline T* Get() const { return p; }
};
class GFxLoaderTask : public GFxTask {
public:
 GFxLoaderTask(int, int);
 virtual ~GFxLoaderTask() throw();
 Ptr<GFxLoadStates> loadStates;
};

class GFxMovieImageLoadTask : public GFxLoaderTask {
public:
    struct Owner {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
        virtual void f12();
        virtual long f13();

        char pad4[0x18];
        GFxMovieDataDef::LoadTaskData* unk1C;
    } *unk1C;
    struct Owner2 {
        char pad0[0x1C];
        FUN_009173F0_owner* unk1C;
    } *unk20;
    File* file;
    union { volatile int unk28; int fileType; };
    GFxResource* imageResource;
    GFxMovieImageLoadTask(GRefCountBaseImpl*, GRefCountBaseImpl*, void*, int, int) throw();
    virtual ~GFxMovieImageLoadTask() throw();
    virtual void FUN_00914440();
};

