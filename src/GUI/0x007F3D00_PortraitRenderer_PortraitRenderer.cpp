namespace Multithreading {
class SynchSafePointer {
public:
    ~SynchSafePointer();
    char pad[0x20];
};
}

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

class CCCreature {
public:
    ~CCCreature();
    char pad[0xD20];
};

class PortraitRenderer : public Multithreading::SynchSafePointer {
public:
    ~PortraitRenderer();
    void Release();
    CCCreature creature;
    CCCreature* sourceCreature;
    unsigned char setUp;
    int cameraRow;
    std::wstring textureName;
};

// FUNCTION: 0x007F3D00
PortraitRenderer::~PortraitRenderer()
{
    Release();
}
