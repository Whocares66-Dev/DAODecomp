class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

// Stand-in with the virtual slots this function reaches (+0x08 and +0x60).
class Model {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void* vf08();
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
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void* vf60();
};

struct ModelLods {
    char pad0[4];
    Model* currentModel;
};

struct AnimBase {
    char pad0[0x18];
    ModelLods* modelLods;
};

struct Components {
    char pad0[0x18];
    ModelLods* modelLods;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetFacialAnimationPlayer();
    void* GetMappedCreature();

    char pad0[0x154];
    Model* model;
    char pad1[0x1C0 - 0x158];
    unsigned int mappedCreatureId;
    char pad2[0x1E0 - 0x1C4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CE3A0
void* EC::Cutscene::Actor::GetFacialAnimationPlayer()
{
    Model* piVar3;
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp == 0) {
            return 0;
        }
        void* pvVar1 = GetMappedCreature();
        if (pvVar1 == 0) {
            return 0;
        }
        Model* o = (Model*)((char*)pvVar1 + 0x70);
        Components* iVar2 = (Components*)o->vf60();
        piVar3 = iVar2->modelLods->currentModel;
    }
    else {
        if (model != 0) {
            piVar3 = model;
        }
        else {
            if (assembledEntity == 0) {
                return 0;
            }
            piVar3 = assembledEntity->modelLods->currentModel;
        }
    }
    if (piVar3 != 0) {
        piVar3 = (Model*)piVar3->vf60();
        if (piVar3 != 0) {
            return piVar3->vf08();
        }
    }
    return 0;
}
