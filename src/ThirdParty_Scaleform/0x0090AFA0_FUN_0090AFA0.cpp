struct GJPEGOutputImpl_jpeglib {
    int unk0;
    int unk4;
    void vfunction4(void* param_1);
};

extern void __cdecl jpeg_copy_critical_parameters(void*, void*);

// FUNCTION: 0x0090AFA0
void GJPEGOutputImpl_jpeglib::vfunction4(void* param_1) {
    jpeg_copy_critical_parameters(param_1, (char*)this + 8);
}
