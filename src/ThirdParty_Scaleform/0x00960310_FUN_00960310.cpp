// Destructs the font resource; when bit 0 of the flag argument is set, frees it through GMemory.
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxFontResource {
public:
    ~GFxFontResource();
    GFxFontResource* vfunction1(unsigned char flags);
};

// FUNCTION: 0x00960310
GFxFontResource* GFxFontResource::vfunction1(unsigned char flags)
{
    this->GFxFontResource::~GFxFontResource();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
