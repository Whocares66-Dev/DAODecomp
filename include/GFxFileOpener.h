#pragma once
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct GFileStat { int lo; int hi; int unk8; int unkC; int unk10; int unk14; };
class GSysFile { char pad[20];
public:
    static __forceinline void* operator new(unsigned int size) throw() {
        void* p = GMemory::Alloc(size);
        if (p) { *(int*)((char*)p+4)=0x56471e89; *(unsigned*)((char*)p+8)=0x9fe1234a; }
        return p;
    }
    GSysFile(const char* path, int mode, int flags) throw();
    static bool GetFileStat(GFileStat* stat, const char* path);
};
struct GFxFile;
struct GFxFileTable { void* a; void (__fastcall *release)(GFxFile*, int); };
struct GFxFile {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual int IsError();
    int unk4;
    GFxFileTable* table;
};
struct GFxLog { char pad[0x14]; };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() {} int refCount; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxState : public GRefCountBase<GFxState> {};
class GFxFileOpenerBase : public GFxState {};
class GFxFileOpener : public GFxFileOpenerBase {
public:
    virtual GSysFile* vfunction2(const char* path);
    virtual __int64 vfunction3(const char* path);
    virtual GFxFile* OpenFileChecked(const char* name, GFxLog* log);
    __forceinline GFxFile* OpenFile(const char* name) { return (GFxFile*)vfunction2(name); }
};

