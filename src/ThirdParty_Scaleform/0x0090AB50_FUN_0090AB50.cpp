#include <new>
class GJPEGInputImpl_jpeglib {
public:
    GJPEGInputImpl_jpeglib(int a, int b, int c) throw();
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GJPEGSystem_jpeglib {
public:
    GJPEGInputImpl_jpeglib* vfunction3(int a, int b);
};
// FUNCTION: 0x0090AB50
GJPEGInputImpl_jpeglib* GJPEGSystem_jpeglib::vfunction3(int a, int b) {
    GJPEGInputImpl_jpeglib* p = (GJPEGInputImpl_jpeglib*)GMemory::Alloc(0x310);
    if (p) {
        return new (p) GJPEGInputImpl_jpeglib(0, a, b);
    }
    return 0;
}
