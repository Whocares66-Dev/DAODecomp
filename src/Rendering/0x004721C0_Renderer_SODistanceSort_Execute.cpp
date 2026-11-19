// Candidate for 0x004721C0 Renderer::SODistanceSort::Execute.

struct Vector3 {
    float x;
    float y;
    float z;
};

class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute();
    virtual void ExecuteOnObject();
    virtual void Get();

    ISubmissionOperation(void* arg);

    int unk4;
    void* unk8;
};

namespace Renderer {

struct CameraDistanceLess {
    unsigned char unk0;
};

struct CameraDistanceGreater {
    unsigned char unk0;
};

class SQObjectVector {
public:
    void SortNearestFirst(const CameraDistanceLess& pred);
};

class SODistanceSort : public ISubmissionOperation {
public:
    SODistanceSort(int farthest);
    virtual void Execute(void* nodes);
    virtual void Get();
    void SortFarthestFirst(CameraDistanceGreater& pred);
    static Vector3 s_eyePosition;
    int farthest;
};

}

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

// FUNCTION: 0x004721C0
void Renderer::SODistanceSort::Execute(void* nodes)
{
    EyeTarget* t = ((Stub*)g_graphics->GetEyeTarget())->GetDword_0xC0();
    t->SetEye(&s_eyePosition);
    switch (this->farthest) {
    case 0: {
        CameraDistanceLess pred;
        pred.unk0 = 0;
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
