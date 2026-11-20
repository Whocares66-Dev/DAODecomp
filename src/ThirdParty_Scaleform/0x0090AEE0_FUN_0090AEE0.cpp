struct jpeg_error_mgr { int unk[1]; };
struct jpeg_compress_struct {
    jpeg_error_mgr* err;
    int unk04[6];
    int image_width, image_height, input_components, in_color_space;
    int unk2c[(0x168-0x2c)/4];
};
struct ResultHolder;
extern "C" jpeg_error_mgr* jpeg_std_error(jpeg_error_mgr*);
extern "C" void jpeg_CreateCompress(jpeg_compress_struct*, int, int);
extern "C" void jpeg_set_defaults(jpeg_compress_struct*);
extern "C" void jpeg_start_compress(jpeg_compress_struct*, int);
void FUN_0090AEB0(ResultHolder*, int);
void FUN_009F7100(jpeg_compress_struct*, int, int);
class GJPEGOutputImpl_jpeglib {
public:
    virtual ~GJPEGOutputImpl_jpeglib();
    int unk04;
    jpeg_compress_struct cinfo;
    jpeg_error_mgr error;
    GJPEGOutputImpl_jpeglib(int, int, int, int);
};
// Initializes a JPEG compressor for the output stream.
// FUNCTION: 0x0090AEE0
GJPEGOutputImpl_jpeglib::GJPEGOutputImpl_jpeglib(int stream, int width, int height, int quality) {
    cinfo.err = jpeg_std_error(&error);
    jpeg_CreateCompress(&cinfo, 0x3e, 0x168);
    FUN_0090AEB0(reinterpret_cast<ResultHolder*>(&cinfo), stream);
    cinfo.image_width = width;
    cinfo.image_height = height;
    cinfo.input_components = 3;
    cinfo.in_color_space = 2;
    jpeg_set_defaults(&cinfo);
    FUN_009F7100(&cinfo, quality, 1);
    jpeg_start_compress(&cinfo, 1);
}

