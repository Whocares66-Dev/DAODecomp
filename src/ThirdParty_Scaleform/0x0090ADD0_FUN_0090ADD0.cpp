#include <setjmp.h>
struct jpeg_decompress_struct;
extern "C" void jpeg_destroy(jpeg_decompress_struct*);
void __stdcall FUN_00419260(void*);
namespace GMemory { void __stdcall Free(void* ptr); }

struct JpegHelperVT { int unk0; void (__fastcall *fn)(void*, int); };
struct JpegHelperObj { int pad0[2]; JpegHelperVT* vt8; };
struct JpegHelper {
    int pad0[7];
    JpegHelperObj* obj;
};

class GJPEGInput {
public:
    virtual ~GJPEGInput() throw();
    int pad4;
};

class GJPEGInputImpl_jpeglib : public GJPEGInput {
    int unk8[6];
    JpegHelper* unk20;
    int unk24[184];
    jmp_buf* unk304;
    unsigned char unk308;
    unsigned char unk309;
public:
    int FUN_0090A9E0();
    virtual ~GJPEGInputImpl_jpeglib() throw();
};

// Destroys the JPEG decompressor state and its helper, then the GJPEGInput base.
// FUNCTION: 0x0090ADD0
GJPEGInputImpl_jpeglib::~GJPEGInputImpl_jpeglib() throw() {
    FUN_0090A9E0();
    JpegHelper* h = unk20;
    if (h) {
        JpegHelperObj* o = h->obj;
        if (o) o->vt8->fn(o, 0);
        GMemory::Free(h);
    }
    unk20 = 0;
    jpeg_destroy((jpeg_decompress_struct*)unk8);
    FUN_00419260(unk304);
}
