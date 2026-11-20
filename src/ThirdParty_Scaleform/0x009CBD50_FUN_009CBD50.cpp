struct ScaleformParam {
    int pad0[59];
    float unkEC;
};
struct ScaleformThing {
    int pad0[11];
    int unk2C;
    float unk30;
    void Update(ScaleformParam* param);
};
// Updates the float at +0x30 using the integer at +0x2c, scaled by 0.001, and the parameter float at +0xec.
// FUNCTION: 0x009CBD50
void ScaleformThing::Update(ScaleformParam* param) {
    unk30 = (float)unk2C * 0.0010000000474974513 + param->unkEC;
}
