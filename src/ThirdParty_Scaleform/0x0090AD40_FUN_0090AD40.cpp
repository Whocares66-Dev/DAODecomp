#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GFile {
public:
    virtual ~GFile();
    virtual void GetFilePath();
    virtual bool IsValid();
};
class GJPEGInputImpl_jpeglib {
public:
    GJPEGInputImpl_jpeglib(int, GFile*) throw();
};
class GJPEGSystem_jpeglib {
public:
    GJPEGInputImpl_jpeglib* FUN_0090AD40(GFile*);
};
// Creates a JPEG input implementation for a valid file.
// FUNCTION: 0x0090AD40
GJPEGInputImpl_jpeglib* GJPEGSystem_jpeglib::FUN_0090AD40(GFile* file) {
    if (file && file->IsValid()) {
        void* p = GMemory::Alloc(0x310);
        if (p) return new (p) GJPEGInputImpl_jpeglib(0, file);
    }
    return 0;
}
