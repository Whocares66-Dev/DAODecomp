// Give the header's unnamed virtual slots their camera declarations.
#define slot3() SetFieldOfView(float)
#define slot17() UnprojectScreenPoint(int, int, Math::Vector4f*, Math::Vector4f*)
#define slot20() GetFrustumCorners(Math::Vector4f*)
#define slot21() GetFrustumPlanes(void*)
#include "Renderer/ICameraInternal.h"  // verified class header (tools/adopt.py)
#undef slot3
#undef slot17
#undef slot20
#undef slot21
namespace Renderer {
class PerspectiveCamera : public ICameraInternal {
public:
    PerspectiveCamera(const ECBase::ECString& name, bool applyAspectCorrection, int queueType);
    virtual ~PerspectiveCamera();
    virtual void SetViewport(int x, int y, int width, int height);
    virtual void SetFieldOfView(float fieldOfView);
    virtual void UnprojectScreenPoint(int x, int y, Math::Vector4f* nearPoint, Math::Vector4f* farPoint);
    virtual void GetFrustumCorners(Math::Vector4f* outCorners);
    virtual void GetFrustumPlanes(void* planesOut);
    virtual void BuildProjection();
    float fieldOfView;
    float aspectRatio;
    unsigned char useDriverAspect;
};
}

extern float g_defaultFieldOfView;
class EclipseGame { public: static EclipseGame* Get(); char pad[0x259]; char flag259; };

// FUNCTION: 0x00A25B30
Renderer::PerspectiveCamera::PerspectiveCamera(const ECBase::ECString& name, bool applyAspectCorrection, int queueType)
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

