#include <setjmp.h>
struct jpeg_decompress_struct { int pad[5]; int unk14; };
extern "C" void jpeg_destroy(jpeg_decompress_struct*);
extern "C" int jpeg_read_header(jpeg_decompress_struct*, int);
class GJPEGInputImpl_jpeglib {
    int pad0[2];
    jpeg_decompress_struct jpeg;
    char pad20[0x304 - 0x20];
    jmp_buf* unk304;
    char unk308, unk309;
public:
    int FUN_0090A960();
};
// Reads the JPEG header and handles a JPEG error.
// FUNCTION: 0x0090A960
int GJPEGInputImpl_jpeglib::FUN_0090A960() {
    if (!unk309) {
        if (setjmp(*unk304)) {
            jpeg_destroy(&jpeg);
            unk308 = 0;
            unk309 = 1;
            return 0;
        }
        if (jpeg.unk14 != 0xca)
            jpeg_read_header(&jpeg, 1);
        unk308 = 1;
        return 1;
    }
    return 0;
}
