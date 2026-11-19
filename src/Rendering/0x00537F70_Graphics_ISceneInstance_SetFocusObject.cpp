// Candidate for 0x00537F70 Graphics::ISceneInstance::SetFocusObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x1A];
    void* focusObject;
    void SetFocusObject(unsigned int object);
};
}

// FUNCTION: 0x00537F70
void Graphics::ISceneInstance::SetFocusObject(unsigned int object)
{
    focusObject = (void*)object;
}
