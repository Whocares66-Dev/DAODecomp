namespace Renderer {

class ScaleformRenderer {
public:
    class Device {
    public:
        virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();
        virtual void slot4();  virtual void slot5();  virtual void slot6();  virtual void slot7();
        virtual void slot8();  virtual void slot9();  virtual void slot10(); virtual void slot11();
        virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
        virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
        virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
        virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
        virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
        virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
        virtual void slot36(); virtual void slot37(); virtual void slot38();
        virtual void slot39(int a, int b);
    };

    int pad0[0x38 / 4];
    Device* unk38;                 // 0x38
    int pad1[(0x3FC - 0x3C) / 4];
    bool unk3FC;                   // 0x3FC

    void ApplyBlendMode(int mode);
};

}

// FUNCTION: 0x00A1FC20
void Renderer::ScaleformRenderer::ApplyBlendMode(int mode)
{
    static int s_blendStates[45];
    if ((unsigned)mode >= 0xf) {
        mode = 0;
    }
    unk38->slot39(0x21, s_blendStates[mode * 3]);
    unk38->slot39(5, s_blendStates[mode * 3 + 1]);
    unk38->slot39(6, s_blendStates[mode * 3 + 2]);
    if (!unk3FC) {
        return;
    }
    if (mode == 0xc) {
        unk38->slot39(0x2f, 1);
        unk38->slot39(0x30, 0xe);
        unk38->slot39(0x31, 8);
        unk38->slot39(0x32, 0x2e);
    } else if (mode == 0xb) {
        unk38->slot39(0x2f, 1);
        unk38->slot39(0x30, 8);
        unk38->slot39(0x31, 9);
        unk38->slot39(0x32, 0x2e);
    } else {
        unk38->slot39(0x2f, 0);
    }
}
