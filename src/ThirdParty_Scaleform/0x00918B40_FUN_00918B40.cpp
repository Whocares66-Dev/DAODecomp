class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxMovieDefImpl {
public:
    ~GFxMovieDefImpl();
    GFxMovieDefImpl* vfunction1(unsigned char flags);
};

// FUNCTION: 0x00918B40
GFxMovieDefImpl* GFxMovieDefImpl::vfunction1(unsigned char flags)
{
    this->GFxMovieDefImpl::~GFxMovieDefImpl();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
