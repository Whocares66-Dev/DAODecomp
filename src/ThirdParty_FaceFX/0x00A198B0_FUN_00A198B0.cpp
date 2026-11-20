namespace OC3Ent {
namespace Face {
class FxMasterBoneList {
public:
    virtual ~FxMasterBoneList();
    int unk4;
    int unk8;
    int unkC;
    FxMasterBoneList();
};
}
}

// FUNCTION: 0x00A198B0
OC3Ent::Face::FxMasterBoneList::FxMasterBoneList()
{
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
}
