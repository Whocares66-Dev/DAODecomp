// Candidate for 0x00A1FBD0 Renderer::ScaleformRenderer::EndDisplay.

namespace Renderer {

class ScaleformDevice;

class ScaleformRenderer {
public:
    class Device {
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
        virtual void slot34();
        virtual void slot35();
        virtual void slot36();
        virtual void slot37();
        virtual void slot38();
        virtual void slot39(int a, int b);
    };

    int pad0[0x38 / 4];
    Device* unk38;
    int pad1[(0x3FC - 0x3C) / 4];
    bool unk3FC;

    void EndDisplay();
};

}

// FUNCTION: 0x00A1FBD0
void Renderer::ScaleformRenderer::EndDisplay()
{
    if (!unk3FC) {
        unk38->slot39(0x2f, 0);
        unk38->slot39(0x32, 0x2e);
    }
}
