#include <setjmp.h>
struct jpeg_decompress_struct;
extern "C" void jpeg_destroy(jpeg_decompress_struct*);
extern "C" unsigned jpeg_read_scanlines(jpeg_decompress_struct*, unsigned char**, unsigned);
class GJPEGInputImpl_jpeglib {
    char pad0[8];
    char unk8[0x2fc];
    jmp_buf* unk304;
    char unk308, unk309;
public:
    int FUN_0090AA70(unsigned char* row);
};
// Reads a JPEG scanline and handles decompression errors.
// FUNCTION: 0x0090AA70
int GJPEGInputImpl_jpeglib::FUN_0090AA70(unsigned char* row) {
    if (!unk309) {
        if (setjmp(*unk304)) {
            jpeg_destroy((jpeg_decompress_struct*)unk8);
            unk308 = 0;
            unk309 = 1;
        } else {
            jpeg_read_scanlines((jpeg_decompress_struct*)unk8, &row, 1);
            return 1;
        }
    }
    return 0;
}
