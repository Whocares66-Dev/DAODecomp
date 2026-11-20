#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GFile {
public:
    virtual ~GFile();
    virtual void GetFilePath();
    virtual bool IsValid();
};
class GJPEGInputImpl_jpeglib {
    char pad[0x310];
public:
    GJPEGInputImpl_jpeglib(GFile*) throw();
};
class GJPEGSystem_jpeglib {
public:
    GJPEGInputImpl_jpeglib* FUN_0090AD00(GFile*);
};
// Creates a JPEG input implementation for a valid file.
// FUNCTION: 0x0090AD00
GJPEGInputImpl_jpeglib* GJPEGSystem_jpeglib::FUN_0090AD00(GFile* file) {
    if (file && file->IsValid()) {
        void* p = GMemory::Alloc(0x310);
        if (p) return new (p) GJPEGInputImpl_jpeglib(file);
    }
    return 0;
}





