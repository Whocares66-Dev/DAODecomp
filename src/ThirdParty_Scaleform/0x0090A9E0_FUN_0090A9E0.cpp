#include <setjmp.h>
struct jpeg_decompress_struct;
extern "C" void jpeg_destroy(jpeg_decompress_struct*);
extern "C" int jpeg_finish_decompress(jpeg_decompress_struct*);
class GJPEGInputImpl_jpeglib {
    int pad0[2];
    int unk8[191];
    jmp_buf* unk304;
    unsigned char unk308;
    unsigned char unk309;
public:
    int FUN_0090A9E0();
};
// Finishes decompression, recording an error if the JPEG operation fails.
// FUNCTION: 0x0090A9E0
int GJPEGInputImpl_jpeglib::FUN_0090A9E0() {
    if (unk309) return 0;
    if (unk308) {
        if (setjmp(*unk304)) {
            jpeg_destroy((jpeg_decompress_struct*)unk8);
            unk308 = 0;
            unk309 = 1;
            return 0;
        }
        jpeg_finish_decompress((jpeg_decompress_struct*)unk8);
        unk308 = 0;
    }
    return 1;
}
