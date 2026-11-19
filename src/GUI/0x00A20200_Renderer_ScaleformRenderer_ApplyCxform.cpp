namespace Renderer {

struct CxformVec4 {
    float x, y, z, w;
};

class ScaleformRenderer {
public:
    class Device {
    public:
        virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
        virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
        virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
        virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
        virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
        virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
        virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
        virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
        virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
        virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
        virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
        virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
        virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
        virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
        virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
        virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
        virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
        virtual void slot68(); virtual void slot69(); virtual void slot70(); virtual void slot71();
        virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
        virtual void SetCxformSlot(int a, int b, void* c);
    };

    int pad0[0x38 / 4];
    Device* unk38;                       // 0x38
    int pad1[(0x48 - 0x3C) / 4];
    int table[(0x104 - 0x48) / 4];       // 0x48, stride 7 ints per index
    int currentIndex;                    // 0x104

    void ApplyCxform(const float* cxform);
};

}

// FUNCTION: 0x00A20200
void Renderer::ScaleformRenderer::ApplyCxform(const float* cxform)
{
    CxformVec4 a;
    CxformVec4 b;
    a.x = cxform[0];
    a.y = cxform[2];
    Device* dev = unk38;
    a.z = cxform[4];
    a.w = cxform[6];
    b.x = cxform[1] / 255.0;
    b.y = cxform[3] / 255.0;
    b.z = cxform[5] / 255.0;
    b.w = cxform[7] / 255.0;

    int* row = (int*)this + currentIndex * 7;
    dev->SetCxformSlot(row[18], row[19], &a);

    dev = unk38;
    row = (int*)this + currentIndex * 7;
    dev->SetCxformSlot(row[18], row[20], &b);
}
