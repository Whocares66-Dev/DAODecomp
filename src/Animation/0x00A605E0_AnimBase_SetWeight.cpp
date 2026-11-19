class StringList {
public:
    bool Contains(void* str);
};

class AnimTreeWeights {
public:
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
    virtual void S08(); virtual void S09(); virtual void S0A(); virtual void S0B();
    virtual void S0C(); virtual void S0D(); virtual void S0E(); virtual void S0F();
    virtual void S10(); virtual void S11();
    virtual bool SetWeightOnTree(void* tree, void* name, float weight, float blend);
    virtual void S13(); virtual void S14();
    virtual float GetWeightOnTree(void* tree, void* name);
};

class AnimModel {
public:
    virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
    virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
    virtual void S08(); virtual void S09(); virtual void S0A(); virtual void S0B();
    virtual void S0C(); virtual void S0D(); virtual void S0E(); virtual void S0F();
    virtual void S10(); virtual void S11(); virtual void S12();
    virtual AnimTreeWeights* GetTreeWeights();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x64 - 0x1C];
    StringList treeNames;

    void* FindTreeNameForClip(void* clipName);
    void ReleaseClipAttachments(void* clip);
    bool SetWeight(void* name, float weight, float blend, void* treeName);
};

// FUNCTION: 0x00A605E0
bool AnimBase::SetWeight(void* name, float weight, float blend, void* treeName)
{
    bool result = false;
    AnimModel* model = modelLods->currentModel;
    if (model != 0) {
        AnimTreeWeights* tree = model->GetTreeWeights();
        if (tree != 0) {
            if (treeName == 0 || !treeNames.Contains(treeName)) {
                treeName = FindTreeNameForClip(name);
            }
            if (treeName != 0) {
                result = tree->SetWeightOnTree(treeName, name, weight, blend);
                float v = tree->GetWeightOnTree(treeName, name);
                if (v != 0.0f) {
                    if (weight == 0.0f) {
                        ReleaseClipAttachments(name);
                    }
                }
            }
        }
    }
    return result;
}
