class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

class ModelComp {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual class AnimBase* GetAnimBase();
};

class Model {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void* GetOrientation(void* outQuat);
};

class AnimBase {
public:
    void* GetOrientation(void* outQuat);
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetOrientation(void* outQuaternion);
    void* GetMappedCreature();

    int pad0[0x154 / 4];
    Model* model;
    int pad1[(0x1C0 - 0x158) / 4];
    unsigned int mappedCreatureId;
    int pad2[(0x1E0 - 0x1C4) / 4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CDEA0
void* EC::Cutscene::Actor::GetOrientation(void* outQuaternion)
{
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* creature = GetMappedCreature();
            if (creature != 0) {
                ModelComp* mc = (ModelComp*)((char*)creature + 0x70);
                void* q = outQuaternion;
                mc->GetAnimBase()->GetOrientation(q);
                return outQuaternion;
            }
        }
    }
    else {
        if (model != 0) {
            model->GetOrientation(outQuaternion);
            return outQuaternion;
        }
        if (assembledEntity != 0) {
            assembledEntity->GetOrientation(outQuaternion);
            return outQuaternion;
        }
    }
    float* o = (float*)outQuaternion;
    o[0] = 0.0f;
    o[1] = 0.0f;
    o[2] = 0.0f;
    o[3] = 1.0f;
    return outQuaternion;
}
