class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxConstShapeWithStyles {
public:
    ~GFxConstShapeWithStyles();
    GFxConstShapeWithStyles* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0094D260
GFxConstShapeWithStyles* GFxConstShapeWithStyles::vfunction1(unsigned char flags)
{
    this->GFxConstShapeWithStyles::~GFxConstShapeWithStyles();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
