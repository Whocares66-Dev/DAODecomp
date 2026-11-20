class GFxShapeWithStyles {
public:
    int pad0[30];
    float field_0x78;
    float field_0x7C;
    float field_0x80;
    float field_0x84;

    void vfunction3(const float* param_1);
};

// FUNCTION: 0x0094CEB0
void GFxShapeWithStyles::vfunction3(const float* param_1)
{
    float uVar1 = param_1[1];
    float uVar2 = param_1[2];
    float uVar3 = param_1[3];

    field_0x78 = param_1[0];
    field_0x7C = uVar1;
    field_0x80 = uVar2;
    field_0x84 = uVar3;
}
