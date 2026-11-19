// Candidate for 0x00554430 Graphics::LockedRect::LockedRect. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class LockedRect {
public:
    LockedRect();
    int pitch;
    void* bits;
};
}

// FUNCTION: 0x00554430
Graphics::LockedRect::LockedRect()
{
    pitch = 0;
    bits = 0;
}
