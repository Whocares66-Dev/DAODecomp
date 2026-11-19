namespace Graphics {

class PhysicsScene {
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
    virtual bool IsSimulationEnabled();
};

class ISceneInstance {
public:
    int pad0[0x33];
    void* physicsScene;
    bool IsPhysicsSimulationEnabled();
};

}

// FUNCTION: 0x00537E00
bool Graphics::ISceneInstance::IsPhysicsSimulationEnabled()
{
    if (physicsScene == 0) {
        return false;
    }
    return ((Graphics::PhysicsScene*)physicsScene)->IsSimulationEnabled();
}
