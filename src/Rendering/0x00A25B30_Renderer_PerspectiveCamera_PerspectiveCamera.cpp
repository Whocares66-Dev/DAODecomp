namespace Renderer {
class ICameraInternal {
public:
    ICameraInternal(void* name, int queueType);
    virtual ~ICameraInternal();
};

class PerspectiveCamera : public ICameraInternal {
public:
    PerspectiveCamera(void* name, bool applyAspectCorrection, int queueType);
    virtual ~PerspectiveCamera();
    int pad1[(0x140 - 4) / 4];
    float fieldOfView;
    float aspectRatio;
    unsigned char useDriverAspect;
};
}

extern float g_defaultFieldOfView;
class EclipseGame { public: static EclipseGame* Get(); char pad[0x259]; char flag259; };

// FUNCTION: 0x00A25B30
Renderer::PerspectiveCamera::PerspectiveCamera(void* name, bool applyAspectCorrection, int queueType)
    : ICameraInternal(name, queueType), fieldOfView(1.5707963705062866f)
{
    this->aspectRatio = 1.0f;
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Get()->flag259 == 0) {
            this->useDriverAspect = applyAspectCorrection;
            return;
        }
    }
    this->useDriverAspect = 0;
}

