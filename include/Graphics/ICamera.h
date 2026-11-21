#pragma once

namespace Graphics {
class ISceneInstance;
class ICamera {
public:
    virtual ~ICamera();
    virtual void SetPositionOrientation(float* position, float* rotation) = 0;
    virtual void SetViewport(int x, int y, int width, int height) = 0;
    virtual void SetFieldOfView(float fov) = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void SetNearFar(float nearPlane, float farPlane);
    virtual int vfunction7();
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void vf58();
    virtual ISceneInstance* CreateGuiScene();
    virtual void SetScene(ISceneInstance* scene);
    virtual void* GetSubmissionQueue(int which);
    virtual void vf68();
};
}

