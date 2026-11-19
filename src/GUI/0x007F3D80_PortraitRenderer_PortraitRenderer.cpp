namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer();
    char pad[0x8];
};
}

namespace std {
class wstring {
public:
    wstring();
    int pad[7];
    ~wstring();
};
}

class CCCreature {
public:
    CCCreature(int objectId, int a, int b);
    ~CCCreature();
    char pad[0xD20];
};

class PortraitRenderer : public Multithreading::SynchSafePointer {
public:
    PortraitRenderer(void* param_1);
    ~PortraitRenderer();
    void Release();
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    CCCreature creature;
    CCCreature* sourceCreature;
    unsigned char setUp;
    int cameraRow;
    std::wstring textureName;
    void ReadPortraitRow();
};

// FUNCTION: 0x007F3D80
PortraitRenderer::PortraitRenderer(void* param_1)
    : Multithreading::SynchSafePointer(0), unk8(0), unkC(0), unk10(0), unk14(0), unk18(0), unk1C(0),
      creature(-1, 0, 1), sourceCreature((CCCreature*)param_1), setUp(0), cameraRow(1)
{
    ReadPortraitRow();
}
