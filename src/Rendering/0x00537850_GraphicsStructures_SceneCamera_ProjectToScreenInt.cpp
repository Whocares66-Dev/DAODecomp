namespace Graphics {
class ICamera {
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
    virtual int ProjectToScreenInt(void* worldPoint, int* outX, int* outY, int arg4);
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    int ProjectToScreenInt(void* worldPoint, int* outX, int* outY, int arg4);
private:
    int pad0;
public:
    Graphics::ICamera* innerCamera;
};
}

// FUNCTION: 0x00537850
int GraphicsStructures::SceneCamera::ProjectToScreenInt(void* worldPoint, int* outX, int* outY, int arg4)
{
    return this->innerCamera->ProjectToScreenInt(worldPoint, outX, outY, arg4);
}
