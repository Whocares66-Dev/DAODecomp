// Candidate for 0x00537870 GraphicsStructures::SceneCamera::UnprojectScreenPoint. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {

class InnerCamera {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void ScreenPointToRay(int x, int y, void* outNear, void* outFar);
};

class SceneCamera {
public:
    void UnprojectScreenPoint(int x, int y, void* outNear, void* outFar);
    struct Data {
        int unk0;
        InnerCamera* innerCamera;
    } SceneCamera_data;
};

}

// FUNCTION: 0x00537870
void GraphicsStructures::SceneCamera::UnprojectScreenPoint(int x, int y, void* outNear, void* outFar)
{
    this->SceneCamera_data.innerCamera->ScreenPointToRay(x, y, outNear, outFar);
}
