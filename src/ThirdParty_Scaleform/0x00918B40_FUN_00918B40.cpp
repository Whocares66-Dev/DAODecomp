#include "gfx/GMemory.h"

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
