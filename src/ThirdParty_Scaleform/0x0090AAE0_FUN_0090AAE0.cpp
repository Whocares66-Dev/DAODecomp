#include <setjmp.h>
extern "C" void jpeg_destroy(void*);
extern "C" void* jpeg_read_coefficients(void*);
class GJPEGInputImpl_jpeglib {
public:
    int pad0[2]; int unk08[191]; jmp_buf* unk304; char unk308; char unk309;
    int FUN_0090AAE0(void** out);
};
// Reads JPEG coefficients, handling a decoder error through the jump buffer.
// FUNCTION: 0x0090AAE0
int GJPEGInputImpl_jpeglib::FUN_0090AAE0(void** out)
{
    if (!unk309) {
        if (setjmp(*unk304)) {
            jpeg_destroy(&unk08);
            unk308 = 0;
            unk309 = 1;
        } else {
            *out = jpeg_read_coefficients(&unk08);
            return 1;
        }
    }
    return 0;
}
