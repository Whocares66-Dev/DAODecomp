#pragma once
#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GFile {
public:
    virtual ~GFile();
    virtual void GetFilePath();
    virtual bool IsValid();
    virtual bool vf0C();
};
class GJPEGInputImpl_jpeglib {
    char pad[0x310];
public:
    GJPEGInputImpl_jpeglib(int, int, int) throw();
    GJPEGInputImpl_jpeglib(GFile*) throw();
    GJPEGInputImpl_jpeglib(int, GFile*) throw();
};
class GJPEGOutputImpl_jpeglib {
    int pad[0x1f8 / 4];
public:
    __forceinline void* operator new(unsigned int size) { return GMemory::Alloc(size); }
    __forceinline void* operator new(unsigned int, void* p) { return p; }
    GJPEGOutputImpl_jpeglib(int, int, int, int) throw();
    GJPEGOutputImpl_jpeglib(void*) throw();
};
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl(); int refCount; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GJPEGSystem : public GRefCountBase<GJPEGSystem> {
public:
    virtual ~GJPEGSystem();
    virtual GJPEGInputImpl_jpeglib* FUN_0090AD00(GFile*) = 0;
    virtual GJPEGInputImpl_jpeglib* vfunction3(int, int) = 0;
    virtual GJPEGInputImpl_jpeglib* FUN_0090AD40(GFile*) = 0;

    virtual GJPEGOutputImpl_jpeglib* FUN_0090B090(void*) = 0;
    virtual GJPEGOutputImpl_jpeglib* FUN_0090B040(GFile*, int, int, int) = 0;

};
class GJPEGSystem_jpeglib : public GJPEGSystem {
public:
    virtual ~GJPEGSystem_jpeglib();
    virtual GJPEGInputImpl_jpeglib* FUN_0090AD00(GFile*);
    virtual GJPEGInputImpl_jpeglib* FUN_0090AD40(GFile*);
    virtual GJPEGInputImpl_jpeglib* vfunction3(int a, int b);
    virtual GJPEGOutputImpl_jpeglib* FUN_0090B040(GFile*, int, int, int);
    virtual GJPEGOutputImpl_jpeglib* FUN_0090B090(void*);
};


