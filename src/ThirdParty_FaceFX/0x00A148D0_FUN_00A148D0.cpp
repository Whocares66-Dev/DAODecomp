// Candidate for 0x00A148D0 FUN_00A148D0. Check: python tools/daocheck.py <this file>

namespace OC3Ent {
namespace Face {

class FxNamedObject {
public:
    FxNamedObject();
    virtual ~FxNamedObject();
    int unk4;
};

// FxObject's data block at +8: four floats, last one 1.0 by default.
struct FxObjectData {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    FxObjectData() { unk0 = 0.0f; unk4 = 0.0f; unk8 = 0.0f; unkC = 1.0f; }
};

// FxBone's own data block at +0x18: six floats, all zero by default.
struct FxBoneData {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    FxBoneData() { unk0 = 0.0f; unk4 = 0.0f; unk8 = 0.0f; unkC = 0.0f; unk10 = 0.0f; unk14 = 0.0f; }
};

class FxBone : public FxNamedObject {
public:
    FxBone();
    virtual ~FxBone();
    FxObjectData objData;
    FxBoneData boneData;
};

}
}

// FUNCTION: 0x00A148D0
OC3Ent::Face::FxBone::FxBone()
{
}
