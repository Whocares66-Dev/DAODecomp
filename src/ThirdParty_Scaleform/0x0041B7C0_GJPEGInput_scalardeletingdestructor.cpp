// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxMovieDataDef {
public:
    ~GFxMovieDataDef();
    GFxMovieDataDef* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0041B7C0
GFxMovieDataDef* GFxMovieDataDef::vfunction1(unsigned char flags)
{
    this->GFxMovieDataDef::~GFxMovieDataDef();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
