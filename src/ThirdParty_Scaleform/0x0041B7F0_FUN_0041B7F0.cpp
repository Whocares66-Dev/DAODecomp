// Destructs the JPEG output object; when bit 0 of the flag argument is set, frees the memory through GMemory.
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GJPEGOutput {
public:
    ~GJPEGOutput();
    GJPEGOutput* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0041B7F0
GJPEGOutput* GJPEGOutput::vfunction1(unsigned char flags)
{
    this->GJPEGOutput::~GJPEGOutput();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
