void jpeg_write_coefficients(void* data, int value);

class GJPEGOutputImpl_jpeglib {
public:
    int unk0;
    int unk1;
    int GJPEGOutputImpl_jpeglib_data;
    void vfunction3(int value);
};

// FUNCTION: 0x0090AF80
void GJPEGOutputImpl_jpeglib::vfunction3(int value) {
    jpeg_write_coefficients(&GJPEGOutputImpl_jpeglib_data, value);
}
