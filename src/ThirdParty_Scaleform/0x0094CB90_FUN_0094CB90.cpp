class GFxConstShapeWithStyles {
public:
    int pad0[19];
    float field_0x4C;
    float field_0x50;
    float field_0x54;
    float field_0x58;

    void vfunction3(const float* param_1);
};

// FUNCTION: 0x0094CB90
void GFxConstShapeWithStyles::vfunction3(const float* param_1)
{
    float uVar1 = param_1[1];
    float uVar2 = param_1[2];
    float uVar3 = param_1[3];

    field_0x4C = param_1[0];
    field_0x50 = uVar1;
    field_0x54 = uVar2;
    field_0x58 = uVar3;
}
