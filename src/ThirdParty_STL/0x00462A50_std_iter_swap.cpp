// Candidate for 0x00462A50 std::iter_swap<General::SafePointer<Renderer::ObjectNodeLightReference> *,General::SafePointer<Renderer::ObjectNodeLightReference> *>. Check: python tools/daocheck.py <this file>
// A standard-library function: the real <algorithm> header, the element type, and an instantiation.
// Under /Ob1 the header's std::swap stays a call (the function becomes a 5-byte tail jump); the original
// has it inlined (copy, two assignments, Reset), as link-time codegen would. Forcing the header's
// `inline` functions to inline reproduces the original's shape, so the header is included with it.

#define inline __forceinline
#include <algorithm>
#undef inline

namespace General {
class SafePointer {
public:
    int unk0;
    unsigned char unk4;
    SafePointer(const SafePointer& source);
    SafePointer& operator=(const SafePointer& source);
    void Reset();
    ~SafePointer() { Reset(); }
};
}

// FUNCTION: 0x00462A50 std::iter_swap
void* g_0_0 = (void*)(void (*)(General::SafePointer*, General::SafePointer*))&std::iter_swap<General::SafePointer*, General::SafePointer*>;
