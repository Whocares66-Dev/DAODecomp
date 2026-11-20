// Candidate for 0x00A61920 AnimBase::SetFlaggedMeshValue.

namespace Graphics { class IBaseObject; }

class AnimModelLods {
public:
    int pad0;
    Graphics::IBaseObject* currentModel;
};

// 0x00A61500 AnimBase::SetMeshes28; __stdcall, ret 8

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool SetMeshes28(Graphics::IBaseObject* model, int value);
    bool SetFlaggedMeshValue(int value);
};

// FUNCTION: 0x00A61920
bool AnimBase::SetFlaggedMeshValue(int value)
{
    AnimModelLods* l = modelLods;
    return SetMeshes28(l->currentModel, value);
}



