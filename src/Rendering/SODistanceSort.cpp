#include "../../include/Renderer/SODistanceSort.h"

Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = (void**)arg;
}

struct Matrix44 {
    float m[4][4];
};

class IRenderable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual Matrix44* GetTransform();
};

void __cdecl _invalid_parameter_noinfo();

void __cdecl _Sort(void** first, void** last, int ideal, Renderer::CameraDistanceGreater pred);

class EyeTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void SetEye(Vector3* eye);
};

class GraphicsDevice {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual EyeTarget* GetEyeTarget();
};

class Stub {
public:
    EyeTarget* GetDword_0xC0();
};

extern GraphicsDevice* g_graphics;

// From src/Rendering/0x0046F450_Renderer_SODistanceSort_SODistanceSort.cpp
// FUNCTION: 0x0046F450
Renderer::SODistanceSort::SODistanceSort(int farthest)
    : ISubmissionOperation(0)
{
    this->farthest = farthest;
}

// From src/Rendering/0x0046F470_Renderer_SODistanceSort_DistanceSquaredToEye.cpp
// FUNCTION: 0x0046F470
float __cdecl Renderer::SODistanceSort::DistanceSquaredToEye(void* object)
{
    IRenderable* r = (IRenderable*)object;
    Matrix44* t = r->GetTransform();
    __declspec(align(16)) Vector3 pos;
    pos.x = t->m[0][3];
    pos.y = t->m[1][3];
    pos.z = t->m[2][3];
    float dx = s_eyePosition.x - pos.x;
    float dy = s_eyePosition.y - pos.y;
    float dz = s_eyePosition.z - pos.z;
    float dist = dx * dx + dy * dy + dz * dz;
    return dist;
}

// From src/Rendering/0x00472060_Renderer_SODistanceSort_SortFarthestFirst.cpp
// FUNCTION: 0x00472060
void Renderer::SODistanceSort::SortFarthestFirst(CameraDistanceGreater& pred)
{
    void** last = (void**)unk8;
    if ((void**)unk4 > last) {
        _invalid_parameter_noinfo();
    }
    void** first = (void**)unk4;
    if (first > (void**)unk8) {
        _invalid_parameter_noinfo();
    }
    CameraDistanceGreater tmp = pred;
    _Sort(first, last, (int)((char*)last - (char*)first) >> 2, tmp);
}

// From src/Rendering/0x004721C0_Renderer_SODistanceSort_Execute.cpp
// FUNCTION: 0x004721C0
void Renderer::SODistanceSort::Execute(void* nodes)
{
    EyeTarget* t = ((Stub*)g_graphics->GetEyeTarget())->GetDword_0xC0();
    t->SetEye(&s_eyePosition);
    switch (this->farthest) {
    case 0: {
        CameraDistanceLess pred;
        pred.dummy = 0;
        ((SQObjectVector*)nodes)->SortNearestFirst(pred);
        break;
    }
    case 1: {
        CameraDistanceGreater pred;
        pred.unk0 = 0;
        ((SODistanceSort*)nodes)->SortFarthestFirst(pred);
        break;
    }
    }
}
