// Candidate for 0x00537F40 Graphics::ISceneInstance::IsActive.

namespace Graphics {
class ISceneInstance {
public:
    int pad0[4];
    unsigned char drawEnabled;
    unsigned char drawOnce;
    bool IsActive();
};
}

// FUNCTION: 0x00537F40
bool Graphics::ISceneInstance::IsActive()
{
    if (drawEnabled == 0 && drawOnce == 0) {
        return false;
    }
    return true;
}
