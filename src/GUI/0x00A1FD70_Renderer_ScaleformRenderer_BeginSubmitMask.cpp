// Candidate for 0x00A1FD70 Renderer::ScaleformRenderer::BeginSubmitMask.

namespace Renderer {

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
        virtual void slot11(int a);
        virtual void slot12();
        virtual void slot13();
        virtual void slot14(int a);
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
    Device* unk38;                 // 0x38
    int pad1[(0x1B4 - 0x3C) / 4];
    int unk1B4;                    // 0x1B4
    int unk1B8;                    // 0x1B8

    void BeginSubmitMask(int mode);
};

}

// FUNCTION: 0x00A1FD70
void Renderer::ScaleformRenderer::BeginSubmitMask(int mode)
{
    unk38->slot39(0x20, 0);
    unk38->slot39(0x13, 1);
    unk38->slot39(0x19, 0xff);
    unk38->slot39(0x14, 0x26);
    unk38->slot39(0x15, 0x26);
    switch (mode) {
    case 0:
        unk38->slot39(0x17, 0x21);
        unk38->slot39(0x16, 0x28);
        unk1B8++;
        unk1B4 = unk1B8;
        if ((unsigned)unk1B8 > 0xc8u) {
            unk1B4 = 1;
            unk1B8 = 1;
            unk38->slot14(0);
            unk38->slot11(4);
        }
        unk38->slot39(0x18, unk1B4);
        break;
    case 1:
        unk38->slot39(0x18, unk1B4);
        unk38->slot39(0x17, 0x1c);
        unk38->slot39(0x16, 0x2c);
        unk1B4++;
        {
            int a = unk1B4;
            int b = unk1B8;
            unk1B8 = ((unsigned)b > (unsigned)a) ? b : a;
        }
        break;
    case 2:
        unk38->slot39(0x18, unk1B4);
        unk38->slot39(0x17, 0x1c);
        unk38->slot39(0x16, 0x2d);
        unk1B4--;
        break;
    }
}
