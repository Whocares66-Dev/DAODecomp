#include <xmmintrin.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring() {}
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Math {
struct Matrix4x4f {
    float m[16];
    Matrix4x4f() {}

};
}

namespace Vector3 {
struct Zero {
    static float s_vector[3];
    static int s_guard;
    __forceinline static float* Get() {
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_vector[0] = 0.0f;
            s_vector[1] = 0.0f;
            s_vector[2] = 0.0f;
        }
        return s_vector;
    }
};
}

namespace D3DDriver {
struct D3DGraphicsObject {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void* s15();
};
struct D3DGraphicsDriverManager {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6();
    virtual D3DGraphicsObject* GetGraphics();
    static D3DGraphicsDriverManager* Get();
};
}

namespace Renderer {
struct SubmissionQueue {
    static void* Create(int type);
};

}
namespace Graphics {
class ICamera {
public:
    virtual ~ICamera();
    virtual void SetPositionOrientation(float*, float*);
    virtual void SetViewport(int, int, int, int);
    virtual void slot3();
    virtual void SetVec120(float*);
    virtual void slot5();
    virtual void SetNearFar(float, float);
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void GetForward(float*);
    virtual void GetUp(float*);
    virtual void GetRight(float*);
    virtual void GetPosition(float*);
    virtual void GetOrientation(float*);
    virtual void slot16();
    virtual void slot17();
    virtual void ProjectToScreenInt(float*, int*, int*, char*);
    virtual void ProjectToScreen(float*, float*, float*, char*);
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
    virtual void SetProjectionMatrix(const Math::Matrix4x4f*);
    virtual void SetViewMatrix(float*);
    virtual void slot33();
    virtual Math::Matrix4x4f GetProjectionMatrix();
    virtual float* GetViewMatrix(float*);
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void BuildProjection();

};
}
namespace Renderer {
class ICameraInternal : public Graphics::ICamera {
public:
    virtual ~ICameraInternal();
    virtual void SetPositionOrientation(float*, float*);
    virtual void SetViewport(int, int, int, int);
    virtual void SetVec120(float*);
    virtual void SetNearFar(float, float);
    virtual void GetForward(float*);
    virtual void GetUp(float*);
    virtual void GetRight(float*);
    virtual void GetPosition(float*);
    virtual void GetOrientation(float*);
    virtual void ProjectToScreenInt(float*, int*, int*, char*);
    virtual void ProjectToScreen(float*, float*, float*, char*);
    virtual void SetProjectionMatrix(const Math::Matrix4x4f*);
    virtual void SetViewMatrix(float*);
    virtual Math::Matrix4x4f GetProjectionMatrix();
    virtual float* GetViewMatrix(float*);

    void* viewport;
    void* data;
    int pad0c;
    volatile float f10;
    float f14;
    float f18;
    int pad1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    volatile bool projectionDirty;
    unsigned char pad31[0x0f];
    Math::Matrix4x4f projection;
    Math::Matrix4x4f view;
    Math::Matrix4x4f cameraToWorld;
    std::wstring name;
    int pad11c;
    float f120;
    float f124;
    float f128;
    int pad12c;
    float nearDistance;
    float farDistance;
    float f138;
    float f13c;

    ICameraInternal(const std::wstring& nm, int queueType);
    void LoadSubmissionProgram();
};
}

// FUNCTION: 0x00465DA0
Renderer::ICameraInternal::ICameraInternal(const std::wstring& nm, int queueType) : f10(0.0f), f14(0.0f), f18(0.0f), f20(0.0f), f24(0.0f), f28(0.0f), f2c(1.0f), projectionDirty(true), name(nm)
{
    float* zv = Vector3::Zero::Get();
    f120 = zv[0];
    f124 = zv[1];
    f128 = zv[2];
    nearDistance = 0.001f;
    farDistance = 1000.0f;
    f138 = 0.0f;
    f13c = 0.0f;
    data = SubmissionQueue::Create(queueType);
    LoadSubmissionProgram();
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    D3DDriver::D3DGraphicsObject* obj = (D3DDriver::D3DGraphicsObject*)mgr->GetGraphics();
    viewport = obj->s15();
    SetViewport(0, 0, 1, 1);
    float q[4];
    q[0] = 0.0f;
    q[1] = 0.0f;
    q[2] = 0.0f;
    q[3] = 1.0f;
    SetPositionOrientation(Vector3::Zero::Get(), q);
}
