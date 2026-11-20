struct JpegContext { int pad[83]; void* jumpBuffer; };
extern "C" int _setjmp3(void*, int);
void jpeg_destroy(void*);
void jpeg_CreateDecompress(void*, int, int);

// Initializes the decompressor, cleaning it up if setjmp reports an error.
#pragma optimize("y", off)
// FUNCTION: 0x0090A5A0
int FUN_0090A5A0(void* state, JpegContext* context)
{
    if (_setjmp3(context->jumpBuffer, 0) != 0) {
        jpeg_destroy(state);
        return 0;
    }
    jpeg_CreateDecompress(state, 0x3e, 0x1b0);
    return 1;
}

