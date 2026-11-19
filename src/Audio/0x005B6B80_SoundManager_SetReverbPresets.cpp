namespace EclipsePrivate {
class CContentRenderer {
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
    virtual void NoOp_4_3C(void* names);
};
}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    void SetReverbPresets(void* names);
};

// FUNCTION: 0x005B6B80
void SoundManager::SetReverbPresets(void* names)
{
    if (renderer) {
        renderer->NoOp_4_3C(names);
    }
}
