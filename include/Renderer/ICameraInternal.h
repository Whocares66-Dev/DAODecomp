#pragma once
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>
#include "ECBase/ECString.h"
#include <Renderer/SubmissionQueue.h>
#include "Graphics/ICamera.h"
namespace Renderer
{
struct ICameraData
{
    virtual ~ICameraData()
    {
    }
};
struct SubmissionQueueProgram;
struct Viewport
{
    virtual int slot0();
    virtual void slot1(int, int, int, int, float, float);
    virtual int slot2();
    virtual int Width();
    virtual int Height();
    virtual int GetWidth();
    virtual int GetHeight();
};
} // namespace Renderer
namespace Math
{
struct __declspec(align(16)) Matrix4x4fBuf
{
    float v[16];
};
} // namespace Math
namespace Renderer
{
class OrthogonalCamera;
class PerspectiveCamera;

class ICameraInternal : public Graphics::ICamera
{
  public:
    virtual ~ICameraInternal();                                            // slot 0, 0x00465CE0
    virtual void SetPositionOrientation(float *position, float *rotation); // override slot 1, matched, 0x00465880
    virtual void SetViewport(int x, int y, int width,
                             int height); // override slot 2, matched, 0x004655B0
    virtual void SetVec120(float *color); // override slot 4, matched, 0x00465850
    virtual int *GetVec120();             // override slot 5, matched, 0x00465870
    virtual void SetNearFar(float nearValue,
                            float farValue);      // override slot 6, matched, 0x00465670
    virtual void SetFloat13C(float value);        // override slot 8, matched, 0x004656C0
    virtual void SetFloat138(float value);        // override slot 9, matched, 0x00465690
    virtual int *GetName();                       // override slot 10, matched, 0x004655A0
    virtual void *GetForward(float *out);         // override slot 11, matched, 0x00465A60
    virtual void *GetUp(float *out);              // override slot 12, matched, 0x00465B30
    virtual void *GetRight(float *out);           // override slot 13, matched, 0x00465B70
    virtual void *GetPosition(float *out);        // override slot 14, matched, 0x00465A20
    virtual void *GetOrientation(float *outQuat); // override slot 15, matched, 0x004656D0
    virtual float GetFar();                       // override slot 16, matched, 0x00465760
    virtual void ProjectToScreenInt(float *world, int *x, int *y,
                                    char *inFront); // override slot 18, matched, 0x00465700
    virtual void ProjectToScreen(float *world, float *x, float *y,
                                 char *inFront);                      // override slot 19, matched, 0x00465BB0
    virtual SubmissionQueue *GetSubmissionQueue(int a0);              // override slot 25, matched, 0x004656F0
    virtual bool IsOrthogonal();                                      // slot 27
    virtual OrthogonalCamera *AsOrthogonalCamera();                   // slot 28
    virtual bool IsPerspective();                                     // slot 29
    virtual PerspectiveCamera *AsPerspectiveCamera();                 // slot 30
    virtual void SetProjectionMatrix(const Math::Matrix4x4f *matrix); // new slot 31, matched, 0x004659E0
    virtual void SetViewMatrix(float *matrix);                        // new slot 32, matched, 0x00465960
    virtual float GetFieldOfView() = 0;
    virtual Math::Matrix4x4f GetProjectionMatrix();          // new slot 34, matched, 0x00465AA0
    virtual float *GetViewMatrix(float *out);                // new slot 35, matched, 0x00465AF0
    virtual void SetSubmissionQueue(SubmissionQueue *queue); // slot 36
    virtual float GetNear();                                 // new slot 37, matched, 0x00465750
    virtual float GetFloat138();                             // new slot 38, matched, 0x004656A0
    virtual float GetFloat13C();                             // new slot 39, matched, 0x004656B0
    virtual void BuildProjection() = 0;
    void ApplyViewport();
    void LoadSubmissionProgram();
    ICameraInternal(const ECBase::ECString &nm, int queueType);
    Viewport *viewport;
    union {
        ICameraData *data;
        SubmissionQueueProgram *program;
    };
    int pad0c;
    union {
        float cachedPosition[4];
        struct
        {
            volatile float f10;
            float f14, f18;
            int pad1c;
        };
    };
    float f20, f24, f28, f2c;
    union {
        volatile bool projectionDirty;
        unsigned char dirty;
    };
    char pad31[15];
    Math::Matrix4x4f projection, view;
    Math::Matrix4x4f cameraToWorld;
    ECBase::ECString name;
    int pad11c;
    union {
        __m128 vec120;
        struct
        {
            float f120, f124, f128;
            int pad12c;
        };
    };
    float nearDistance;
    float farDistance;
    union {
        float field138;
        float unk138;
        float f138;
    };
    union {
        float unk13C;
        float f13c;
    };
};
} // namespace Renderer
