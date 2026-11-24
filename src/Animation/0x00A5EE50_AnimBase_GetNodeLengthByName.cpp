// Candidate for 0x00A5EE50 AnimBase::GetNodeLengthByName.
#include "ECBase/ECString.h"


class AnimNode {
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
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual float GetLength(void* name, void* tree);
};

class AnimModel {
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
    virtual AnimNode* GetNode();
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

class AnimBase {
public:
    void* FindTreeNameForClip(void* clipName);
    int pad0[6];
    AnimModelLods* modelLods;
    int GetNodeLengthByName(void* param_1);
};

// The tree name is the caller's temporary, built before the node is reached (no /GS buffer cookie).
static __forceinline int NodeLength(const ECBase::ECString& tree, AnimBase* self, void* name)
{
    AnimNode* node = self->modelLods->currentModel->GetNode();
    int r = (int)(node->GetLength(name, (void*)&tree) * 1000.0);
    return r;
}

// FUNCTION: 0x00A5EE50
int AnimBase::GetNodeLengthByName(void* param_1)
{
    void* tree = FindTreeNameForClip(param_1);
    if (tree != 0) {
        AnimNode* node = modelLods->currentModel->GetNode();
        return (int)(node->GetLength(param_1, tree) * 1000.0);
    }
    return NodeLength(L"", this, param_1);
}
