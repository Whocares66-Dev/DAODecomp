// Destructs the shape-with-styles object; when bit 0 of the flag argument is set, frees the memory through GMemory.
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxShapeWithStyles {
public:
    ~GFxShapeWithStyles();
    GFxShapeWithStyles* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0094D280
GFxShapeWithStyles* GFxShapeWithStyles::vfunction1(unsigned char flags)
{
    this->GFxShapeWithStyles::~GFxShapeWithStyles();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
