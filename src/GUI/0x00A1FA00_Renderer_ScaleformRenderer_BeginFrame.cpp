namespace Graphics {
class Driver {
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
Driver* __cdecl GetCurrentDriver();
}

extern bool DAT_00C4BDE4;

namespace Renderer {
class ScaleformRenderer {
public:
    int pad0[0x1B4 / 4];
    int unk1B4;
    int unk1B8;
    int pad1[(0x23C - 0x1BC) / 4];
    volatile int unk23C;
    volatile int unk240;
    int pad2[(0x268 - 0x244) / 4];
    int unk268;
    int unk26C;
    void BeginFrame();
};
}

// FUNCTION: 0x00A1FA00
void Renderer::ScaleformRenderer::BeginFrame()
{
    unk1B4 = 0;
    unk1B8 = 0;
    Graphics::GetCurrentDriver()->slot39(0x2e, 0);
    bool b = DAT_00C4BDE4;
    if (!b) {
        unk268 = 0;
        unk26C = 0;
    }
    unk240 = 0;
    unk23C = 0;
}
