void* jpeg_std_error(void*);
void jpeg_CreateCompress(void*, int, int);
void FUN_0090AEB0(void*, void*);
class GJPEGOutputImpl_jpeglib {
public:
    virtual ~GJPEGOutputImpl_jpeglib();
    int pad0[1];
    struct Data { void* error; int pad[0x170 / 4 - 3]; int unk170; } data;
    GJPEGOutputImpl_jpeglib(void* param);
};
// FUNCTION: 0x0090B000
GJPEGOutputImpl_jpeglib::GJPEGOutputImpl_jpeglib(void* param) {
    data.error = jpeg_std_error(&data.unk170);
    jpeg_CreateCompress(&data, 0x3e, 0x168);
    FUN_0090AEB0(&data, param);
}

