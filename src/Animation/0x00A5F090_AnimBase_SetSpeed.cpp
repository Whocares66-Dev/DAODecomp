class AnimModelNode {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual bool SetSpeed(void* treeName, void* name, float rate);
};

class AnimModel {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual AnimModelNode* GetRootNode();
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    void* FindTreeNameForClip(void* clipName);
    bool SetSpeed(void* name, float rate, void* treeName);
};

// FUNCTION: 0x00A5F090
bool AnimBase::SetSpeed(void* name, float rate, void* treeName)
{
    bool result = false;
    AnimModel* model = modelLods->currentModel;
    if (model != 0) {
        AnimModelNode* node = model->GetRootNode();
        if (node != 0) {
            if (treeName == 0) {
                treeName = FindTreeNameForClip(name);
            }
            if (treeName != 0) {
                result = node->SetSpeed(treeName, name, rate);
            }
        }
    }
    return result;
}
