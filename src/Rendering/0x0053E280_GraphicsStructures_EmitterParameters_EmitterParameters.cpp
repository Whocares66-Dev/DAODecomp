void* __cdecl memset(void* dst, int value, unsigned int count);

namespace GraphicsStructures {
class EmitterParameters {
public:
    EmitterParameters();
    int pad0[0xf];
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    int pad1[1];
    float unk50;
    float unk54;
    float unk58;
    int pad2[2];
    float unk64;
    int pad3[1];
    float unk6C;
    float unk70;
    float unk74;
    float unk78;
    int pad4[5];
    float unk90;
    float unk94;
    float unk98;
    int pad5[1];
    float unkA0;
    float unkA4;
    float unkA8;
    int pad6[5];
    float unkC0;
    float unkC4;
    float unkC8;
    int pad7[1];
    float unkD0;
    float unkD4;
    float unkD8;
    int pad8[1];
};
}

// FUNCTION: 0x0053E280
GraphicsStructures::EmitterParameters::EmitterParameters()
{
    unk3C = 0.0f;
    unk40 = 0.0f;
    unk44 = 0.0f;
    unk48 = 0.0f;
    unk50 = 0.0f;
    unk54 = 0.0f;
    unk58 = 0.0f;
    unk6C = 0.0f;
    unk70 = 0.0f;
    unk74 = 0.0f;
    unk78 = 0.0f;
    unk90 = 0.0f;
    unk94 = 0.0f;
    unk98 = 0.0f;
    unkA0 = 0.0f;
    unkA4 = 0.0f;
    unkA8 = 0.0f;
    unkC0 = 0.0f;
    unkC4 = 0.0f;
    unkC8 = 0.0f;
    unkD0 = 0.0f;
    unkD4 = 0.0f;
    unkD8 = 0.0f;
    memset(this, 0, 0xe0);
    unk64 = -1.0f;
}
