class AnimModel;

class AnimModel {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual AnimModel* GetNode();
    virtual bool SetBlendCurveNode(void* treeName, void* name, void* curve, bool fadeIn);
};

class AnimModelLods {
public:
    int unk0;
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x14];
    void* sceneInstance;
    AnimModelLods* modelLods;
    void* FindTreeNameForClip(void* clipName);
    bool SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName);
};

// FUNCTION: 0x00A5EF30
bool AnimBase::SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName)
{
    bool result = false;
    AnimModel* model = modelLods->currentModel;
    if (model) {
        AnimModel* node = model->GetNode();
        if (node) {
            if (!treeName) {
                treeName = FindTreeNameForClip(name);
                if (!treeName) goto done;
            }
            result = node->SetBlendCurveNode(treeName, name, curve, fadeIn);
        }
    }
done:
    return result;
}
