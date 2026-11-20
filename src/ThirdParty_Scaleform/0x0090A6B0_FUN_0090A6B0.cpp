#include <setjmp.h>
struct jpeg_decompress_struct { char pad[0x14]; int unk14; };
extern "C" void jpeg_destroy(jpeg_decompress_struct*);
extern "C" int jpeg_read_header(jpeg_decompress_struct*, int);
extern "C" int jpeg_start_decompress(jpeg_decompress_struct*);
class GJPEGInputImpl_jpeglib {
public:
    char pad0[8];
    jpeg_decompress_struct jpeg;
    char pad20[0x304-0x20];
    jmp_buf* unk304;
    char unk308, unk309;
    int FUN_0090A6B0();
};
// Starts JPEG decompression, handling a library error through the jump buffer.
// FUNCTION: 0x0090A6B0
int GJPEGInputImpl_jpeglib::FUN_0090A6B0() {
    if (!unk309) {
        if (setjmp(*unk304)) {
            jpeg_destroy(&jpeg);
            unk308 = 0;
            unk309 = 1;
            return 0;
        }
        if (jpeg.unk14 != 0xca) jpeg_read_header(&jpeg, 1);
        jpeg_start_decompress(&jpeg);
        unk308 = 1;
        return 1;
    }
    return 0;
}
