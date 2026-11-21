#include <xmmintrin.h>
#include "Renderer/RenderContext.h"  // verified class header (tools/adopt.py)

namespace Renderer {
class ICameraInternal {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void* GetViewMatrix(void* out);
    virtual void* GetProjectionMatrix(void* out);
    virtual void slot36();
    virtual void slot37();
    virtual float GetLodFloat();
    void ApplyViewport();
    void SetFloat13C(float value);
};
}

namespace Renderer {

}

namespace SpeedTree {
void SetCameraAndLodFactor(void* camera);
}

namespace Renderer {
class Renderer {
public:
    static void __stdcall ApplyCamera(void* camera, void* viewState);
};
}

// FUNCTION: 0x004597D0
void __stdcall Renderer::Renderer::ApplyCamera(void* camera, void* viewState)
{
    ::Renderer::ICameraInternal* cam = (::Renderer::ICameraInternal*)camera;
    int buf[16];
    cam->ApplyViewport();
    SpeedTree::SetCameraAndLodFactor(camera);
    __m128* src = (__m128*)cam->GetViewMatrix(buf);
    __m128* dst = (__m128*)viewState;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    ::Renderer::RenderContext* rc = (::Renderer::RenderContext*)viewState;
    void* matrix = cam->GetProjectionMatrix(buf);
    rc->SetViewMatrix(matrix);
    ((::Renderer::ICameraInternal*)viewState)->SetFloat13C(cam->GetLodFloat());
}
