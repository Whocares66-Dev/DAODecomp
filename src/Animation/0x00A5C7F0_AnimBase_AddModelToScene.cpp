namespace Graphics {
class ISceneInstance {
public:
    void AddObject(void* model, int flag);
};
}

class SceneModelBase {
public:
    virtual int unk00();
    virtual int unk04();
    virtual int unk08();
    virtual int unk0C();
    virtual int unk10();
    virtual int unk14();
    virtual int unk18();
    virtual int unk1C();
    virtual int unk20();
    virtual int unk24();
    virtual int unk28();
    virtual int unk2C();
    virtual int unk30();
    virtual int unk34();
    virtual int unk38();
    virtual int unk3C();
    virtual int unk40();
    virtual int unk44();
    virtual int unk48();
    virtual int unk4C();
    virtual int unk50();
    virtual int unk54();
    virtual int unk58();
    virtual int unk5C();
    virtual int unk60();
    virtual int unk64();
    virtual int unk68();
    virtual int unk6C();
    virtual int unk70();
    virtual int unk74();
    virtual int unk78();
    virtual int unk7C();
    virtual int unk80();
    virtual int unk84();
    virtual int unk88();
    virtual int unk8C();
    virtual int unk90();
    virtual int unk94();
    virtual int unk98();
    virtual int unk9C();
    virtual int unkA0();
    virtual int IsModelHidden();
};

class AnimBase {
public:
    char pad0[0x14];
    Graphics::ISceneInstance* sceneInstance;
    void AddModelToScene(void* model);
};

// FUNCTION: 0x00A5C7F0
void AnimBase::AddModelToScene(void* model)
{
    if (sceneInstance != 0 && model != 0) {
        SceneModelBase* obj = (SceneModelBase*)((char*)model - 8);
        if (obj->IsModelHidden() == 0) {
            sceneInstance->AddObject(model, 1);
        }
    }
}
