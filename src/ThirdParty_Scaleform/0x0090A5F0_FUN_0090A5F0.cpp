// Candidate for 0x0090A5F0 FUN_0090A5F0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.
#include <setjmp.h>

// JPEG decoder entry: setjmp guard around jpeg_read_header; on longjmp, destroys the decoder and fails.
struct JpegSetjmpOwner {
    char pad0[0x14c];
    int* setjmpBuffer;   // jmp_buf pointer at +0x14c
};

void jpeg_destroy(void* cinfo);
void jpeg_read_header(void* cinfo, int requireImage);

// FUNCTION: 0x0090A5F0
int FUN_0090A5F0(void* cinfo, JpegSetjmpOwner* owner, int requireImage)
{
    if (setjmp(owner->setjmpBuffer) != 0) {
        jpeg_destroy(cinfo);
        return 0;
    }
    jpeg_read_header(cinfo, requireImage);
    return 1;
}
