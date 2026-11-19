// Candidate for 0x00537C60 Graphics::ISceneInstance::SetCamera.

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x30];
    void* camera;
    unsigned char ownsCamera;
    void SetCamera(void* camera, bool ownsCamera, unsigned char setOwnership);
};
}

// FUNCTION: 0x00537C60
void Graphics::ISceneInstance::SetCamera(void* camera, bool ownsCamera, unsigned char setOwnership)
{
    this->camera = camera;
    if (setOwnership == 1) {
        this->ownsCamera = ownsCamera;
    }
}
