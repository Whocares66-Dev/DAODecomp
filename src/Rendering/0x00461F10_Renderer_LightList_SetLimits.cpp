// Candidate for 0x00461F10 Renderer::LightList::SetLimits. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class LightList {
public:
    int first;
    int second;
    void SetLimits(int a, int b);
};
}

// FUNCTION: 0x00461F10
void Renderer::LightList::SetLimits(int a, int b) {
    second = a;
    first = b;
}
