class GJPEGInputImpl_jpeglib {
    int pad0[8];
    unsigned* unk20;
public:
    void vfunction2();
};

// FUNCTION: 0x0090A940
void GJPEGInputImpl_jpeglib::vfunction2() {
    unsigned* p = unk20;
    if (p) {
        p[1] = 0;
        p[0] = 0;
    }
}
