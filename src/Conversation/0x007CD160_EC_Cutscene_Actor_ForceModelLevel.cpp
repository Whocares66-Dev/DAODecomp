namespace Stub {
void NoOp(int x);
}

class AnimBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SetModelLevel(int lod, int flag);
    void SetUnavailableLevels(unsigned int levels);
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void ForceModelLevel(AnimBase* modelHolder);

    char pad0[0x4e8];
    int lod;
};
}
}

// FUNCTION: 0x007CD160
void EC::Cutscene::Actor::ForceModelLevel(AnimBase* modelHolder)
{
    if (modelHolder != 0) {
        Stub::NoOp(9);
        modelHolder->SetUnavailableLevels(~(1u << lod) & 0xf);
        modelHolder->SetModelLevel(lod, 0);
        Stub::NoOp(9);
    }
}
