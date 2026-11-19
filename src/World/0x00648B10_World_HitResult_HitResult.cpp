namespace World {
class HitResult {
public:
    float unk0;
    float unk4;
    float unk8;
    int unkC;
    int unk10;
    int unk14;
    char unk18;
    int unk1C;
    HitResult();
};
}

// FUNCTION: 0x00648B10
World::HitResult::HitResult()
{
    float z = 0.0f;
    unk0 = z;
    unk4 = z;
    unk10 = 0;
    unk8 = z;
    unk14 = -1;
    unk18 = 0;
    unk1C = 0;
}
