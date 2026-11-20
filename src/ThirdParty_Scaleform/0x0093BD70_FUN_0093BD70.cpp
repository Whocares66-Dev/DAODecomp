class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxMovieDataDef {
public:
    ~GFxMovieDataDef();
    GFxMovieDataDef* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0093BD70
GFxMovieDataDef* GFxMovieDataDef::vfunction1(unsigned char flags)
{
    this->GFxMovieDataDef::~GFxMovieDataDef();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
