namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

// stand-in for the virtual objects this function calls through
class Iface {
public:
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void vf4() {}
    virtual void vf5() {}
    virtual void vf6() {}
    virtual void vf7() {}
    virtual void vf8() {}
    virtual void vf9(void* a, void* b) {}
    virtual void vf10() {}
    virtual void vf11() {}
    virtual void vf12() {}
    virtual void vf13() {}
    virtual void vf14() {}
    virtual void vf15() {}
    virtual void vf16() {}
    virtual void vf17() {}
    virtual void vf18() {}
    virtual void* vf19() { return 0; }
    virtual void vf20() {}
    virtual void vf21() {}
    virtual void vf22() {}
    virtual void vf23() {}
    virtual void* vf24() { return 0; }
    virtual void vf25(void* a, void* b) {}
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void RemoveAnimation(std::wstring* treeName, std::wstring* clipName);
    void* GetMappedCreature();

    char pad0[0x154];
    void* model;
    char pad1[0x1c0 - 0x158];
    unsigned int mappedCreatureId;
    char pad2[0x1e0 - 0x1c4];
    void* assembledEntity;
};
}
}

extern void* g_clientExoApp;

// FUNCTION: 0x007CE290
void EC::Cutscene::Actor::RemoveAnimation(std::wstring* treeName, std::wstring* clipName)
{
    if (clipName->pad[5] != 0) {
        if (mappedCreatureId != 0xffffffff) {
            if (g_clientExoApp != 0) {
                void* creature = GetMappedCreature();
                if (creature != 0) {
                    Iface* sub = (Iface*)((Iface*)((char*)creature + 0x70))->vf24();
                    sub->vf25(clipName, treeName);
                    return;
                }
            }
        }
        else if (model != 0) {
            if ((unsigned)treeName->pad[5] > 4) {
                Iface* obj = (Iface*)((Iface*)model)->vf19();
                ((Iface*)obj)->vf9(treeName, clipName);
            }
        }
        else if (assembledEntity != 0) {
            ((Iface*)assembledEntity)->vf25(clipName, treeName);
        }
    }
}
