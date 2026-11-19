// Candidate for 0x00A28620 TreeInstance::TreeInstance. Check: python tools/daocheck.py <this file>

class TreeInstance {
public:
    TreeInstance();
    int pad0[4];
    float unk10;
    float unk14;
    float unk18;
    int pad1;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    int pad2;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
};

// FUNCTION: 0x00A28620
TreeInstance::TreeInstance()
{
    unk10 = 0.0f;
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk20 = 0.0f;
    unk24 = 0.0f;
    unk28 = 0.0f;
    unk2C = 1.0f;
    unk34 = 0.0f;
    unk38 = 0.0f;
    unk3C = 0.0f;
    unk40 = 0.0f;
}
