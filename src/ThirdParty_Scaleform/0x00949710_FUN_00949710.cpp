// Destructs a shape base; when bit 0 of the flag argument is set, frees the
// object through GMemory.
class GMemory
{
  public:
    static void __stdcall Free(void *ptr);
};

class GFxShapeBase
{
  public:
    ~GFxShapeBase();
    GFxShapeBase *vfunction1(unsigned char flags);
};

// FUNCTION: 0x00949710
GFxShapeBase *GFxShapeBase::vfunction1(unsigned char flags)
{
    this->GFxShapeBase::~GFxShapeBase();
    if (flags & 1)
    {
        GMemory::Free(this);
    }
    return this;
}
