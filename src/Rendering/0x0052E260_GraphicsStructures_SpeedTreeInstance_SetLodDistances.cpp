namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    char pad0[0x110];
    float size;
    char pad1[0x116 - 0x114];
    signed char drawDistanceStep;
    char pad2[0x118 - 0x117];
    float nearDistanceSquared;
    float farDistanceSquared;
    void SetLodDistances();
};
}

extern float g_treeLodDistances;
extern float DAT_00bf73e4;
extern float DAT_00bf73e8;
extern float DAT_00bf73ec;

// FUNCTION: 0x0052E260
void GraphicsStructures::SpeedTreeInstance::SetLodDistances()
{
    static const float s_maxLodSize = 30.0f;
    static const double s_sizeRange = 28.0;
    static const float s_nearDistanceScaleByDrawDistance[4] = { 1.0f, 1.5f, 2.0f, 0.001f };
    static const float s_farDistanceScaleByDrawDistance[4] = { 1.0f, 1.5f, 2.0f, 0.004f };

    float fVar1 = size;
    float local8 = (fVar1 > 2.0f) ? fVar1 : 2.0f;
    if (local8 < 30.0) {
        if (!(fVar1 > 2.0f)) {
            fVar1 = 2.0f;
        }
    } else {
        fVar1 = s_maxLodSize;
    }
    int iVar2 = drawDistanceStep * 4;
    float t = (float)(((double)fVar1 - 2.0) / s_sizeRange);
    float nearLerp = (DAT_00bf73e4 - g_treeLodDistances) * t + g_treeLodDistances;
    float nearD = nearLerp * *(float*)((char*)s_nearDistanceScaleByDrawDistance + iVar2);
    float farLerp = (DAT_00bf73ec - DAT_00bf73e8) * t + DAT_00bf73e8;
    float farD = farLerp * *(float*)((char*)s_farDistanceScaleByDrawDistance + iVar2);
    nearDistanceSquared = nearD * nearD;
    farDistanceSquared = farD * farD;
}
