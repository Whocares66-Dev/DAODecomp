namespace EC {
namespace Cutscene {
class Actor;
}
}

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual AnimBase* vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    void ForwardAnimatable9C();
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void ResetModelAnimation();
    void* GetMappedCreature();

    int pad0[0x154 / 4];
    void* model;
    int pad1[(0x1C0 - 0x158) / 4];
    unsigned int mappedCreatureId;
    int pad2[(0x1E0 - 0x1C4) / 4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CE600
void EC::Cutscene::Actor::ResetModelAnimation()
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* c = GetMappedCreature();
            if (c != 0) {
                AnimBase* e = ((AnimBase*)((char*)c + 0x70))->vf60();
                e->ForwardAnimatable9C();
            }
        }
        return;
    }
    if (model != 0) {
        AnimBase* m = ((AnimBase*)model)->vf4C();
        m->vf9C();
        return;
    }
    if (assembledEntity != 0) {
        assembledEntity->ForwardAnimatable9C();
    }
}
