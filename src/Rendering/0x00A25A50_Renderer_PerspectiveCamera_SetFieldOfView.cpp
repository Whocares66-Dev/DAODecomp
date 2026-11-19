// Candidate for 0x00A25A50 Renderer::PerspectiveCamera::SetFieldOfView. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class PerspectiveCamera {
public:
    int pad0[12];
    bool projectionDirty;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    int pad1[67];
    float fieldOfView;
    void SetFieldOfView(float fieldOfView);
};
}

// FUNCTION: 0x00A25A50
void Renderer::PerspectiveCamera::SetFieldOfView(float fieldOfView)
{
    this->projectionDirty = true;
    this->fieldOfView = fieldOfView;
}
