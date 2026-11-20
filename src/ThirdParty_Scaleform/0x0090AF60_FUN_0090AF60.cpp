// Candidate for 0x0090AF60 FUN_0090AF60. Check: python tools/daocheck.py <this file>

typedef unsigned char JSAMPLE;
typedef JSAMPLE* JSAMPROW;
typedef JSAMPROW* JSAMPARRAY;

int jpeg_write_scanlines(void* cinfo, JSAMPARRAY scanlines, unsigned num_lines);

class GJPEGOutputImpl_jpeglib {
public:
    int pad0[2];
    void vfunction2(JSAMPROW row);
};

// FUNCTION: 0x0090AF60
void GJPEGOutputImpl_jpeglib::vfunction2(JSAMPROW row)
{
    jpeg_write_scanlines((char*)this + 8, (JSAMPARRAY)&row, 1);
}
