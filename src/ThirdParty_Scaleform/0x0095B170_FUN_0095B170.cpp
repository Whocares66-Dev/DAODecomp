class GFxMovieRoot {
public:
    float pad0[38];
    float field_0x98;
    float field_0x9C;
    float field_0xA0;
    float field_0xA4;

    void vfunction29(const float* param_1);
};

// FUNCTION: 0x0095B170
void GFxMovieRoot::vfunction29(const float* param_1)
{
    float uVar1 = param_1[1];
    float uVar2 = param_1[2];
    float uVar3 = param_1[3];

    field_0x98 = param_1[0];
    field_0x9C = uVar1;
    field_0xA0 = uVar2;
    field_0xA4 = uVar3;
}
