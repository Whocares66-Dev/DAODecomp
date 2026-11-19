namespace GraphicsStructures {
class Splat {
public:
    float unk0;
    float unk4;
    float unk8;
    char pad0C[4];
    float unk10;
    float unk14;
    float unk18;
    char pad1C[4];
    float age;
    float inverseLife;
    float unk28;
    float unk2C;
    float unk30;
    char pad34[0x40 - 0x34];
    int poolSlot;
    char pad44[0x50 - 0x44];

    Splat();
};

// FUNCTION: 0x0053E310
Splat::Splat() {
    unk30 = unk2C = unk28 = inverseLife = age = unk18 = unk14 = unk10 = unk8 = unk4 = unk0 = 0.0f;
}
}
