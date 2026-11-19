namespace Graphics {
class ICamera {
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
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetSubmissionQueue(int which);
};
class ISceneInstance {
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
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetSubmissionQueue(int which);
};
}

namespace GraphicsStructures {
class SceneCamera {
public:
    void* GetSubmissionQueue(int which);
private:
    int pad0[1];
public:
    struct Data {
        Graphics::ICamera* innerCamera;
        int pad1[7];
        Graphics::ISceneInstance* scene;
    } SceneCamera_data;
};
}

// FUNCTION: 0x00537890
void* GraphicsStructures::SceneCamera::GetSubmissionQueue(int which)
{
    if (which == 0) {
        if (this->SceneCamera_data.innerCamera != 0) {
            return this->SceneCamera_data.innerCamera->GetSubmissionQueue(0);
        }
    }
    else if (which == 1 && this->SceneCamera_data.scene != 0) {
        return this->SceneCamera_data.scene->GetSubmissionQueue(1);
    }
    return 0;
}
