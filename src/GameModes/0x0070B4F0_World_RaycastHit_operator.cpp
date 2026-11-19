// Candidate for 0x0070B4F0 World::RaycastHit::operator=. Check: python tools/daocheck.py <this file>

namespace World {
class RaycastHit {
public:
    float unk0;
    float unk4;
    float unk8;
    char pad0C[0x4];
    int unk10;
    int unk14;
    unsigned char unk18;
    char pad19[0x3];
    int unk1C;
    int unk20;
    int unk24;
    int unk28;

    RaycastHit& operator=(const RaycastHit& src);
};
}

// FUNCTION: 0x0070B4F0
World::RaycastHit& World::RaycastHit::operator=(const RaycastHit& src)
{
    unk0 = src.unk0;
    unk4 = src.unk4;
    unk8 = src.unk8;
    unk10 = src.unk10;
    unk14 = src.unk14;
    unk18 = src.unk18;
    unk1C = src.unk1C;
    unk20 = src.unk20;
    unk24 = src.unk24;
    unk28 = src.unk28;
    return *this;
}
