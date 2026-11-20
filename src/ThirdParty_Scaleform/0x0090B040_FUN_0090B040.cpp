#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GFile {
public:
    virtual ~GFile();
    virtual void GetFilePath();
    virtual bool IsValid();
    virtual bool vf0C();
};
class GJPEGOutputImpl_jpeglib {
public:
    GJPEGOutputImpl_jpeglib(int, int, int, int) throw();
};
class GJPEGSystem_jpeglib {
public:
    GJPEGOutputImpl_jpeglib* FUN_0090B040(GFile*, int, int, int);
};
// Checks the file and creates a JPEG output implementation.
// FUNCTION: 0x0090B040
GJPEGOutputImpl_jpeglib* GJPEGSystem_jpeglib::FUN_0090B040(GFile* file, int width, int height, int quality) {
    if (file && file->vf0C()) {
        void* p = GMemory::Alloc(0x1f8);
        if (p) return new (p) GJPEGOutputImpl_jpeglib((int)file, width, height, quality);
    }
    return 0;
}


