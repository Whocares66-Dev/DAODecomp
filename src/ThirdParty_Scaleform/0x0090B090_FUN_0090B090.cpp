namespace GMemory { void* __stdcall Alloc(unsigned int); }
class GJPEGOutputImpl_jpeglib {
    int pad[0x1f8 / 4];
public:
    __forceinline void* operator new(unsigned int size) { return GMemory::Alloc(size); }
    GJPEGOutputImpl_jpeglib(void*) throw();
};
class GJPEGSystem_jpeglib {
public:
    GJPEGOutputImpl_jpeglib* FUN_0090B090(void*);
};
// Creates a JPEG output object when the supplied stream is usable.
// FUNCTION: 0x0090B090
GJPEGOutputImpl_jpeglib* GJPEGSystem_jpeglib::FUN_0090B090(void* stream) {
    if (stream && ((bool (__thiscall *)(void*))(*(void***)stream)[3])(stream))
        return new GJPEGOutputImpl_jpeglib(stream);
    return 0;
}
