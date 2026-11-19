namespace Math {
class Matrix4x4f {
public:
    int pad0[16];
    void SetRow(unsigned int row, float* v);
};
}

namespace GraphicsStructures {
class GetZeroVector4 {
public:
    static float s_zero[4];
    static unsigned int s_guard;
};

class ObjectNodeLightProbeBlueprint {
public:
    int unk0[0x160 / 4];
    Math::Matrix4x4f irradianceRed;
    Math::Matrix4x4f irradianceGreen;
    Math::Matrix4x4f irradianceBlue;
    void ClearIrradiance();
};
}

namespace GraphicsStructures {
__forceinline static void EnsureZeroVector4()
{
    if ((GetZeroVector4::s_guard & 1) == 0) {
        GetZeroVector4::s_guard = GetZeroVector4::s_guard | 1;
        GetZeroVector4::s_zero[0] = 0.0f;
        GetZeroVector4::s_zero[1] = 0.0f;
        GetZeroVector4::s_zero[2] = 0.0f;
        GetZeroVector4::s_zero[3] = 0.0f;
    }
}
}

// FUNCTION: 0x0055F460
void GraphicsStructures::ObjectNodeLightProbeBlueprint::ClearIrradiance()
{
    EnsureZeroVector4();
    irradianceRed.SetRow(0, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceRed.SetRow(1, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceRed.SetRow(2, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceRed.SetRow(3, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceGreen.SetRow(0, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceGreen.SetRow(1, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceGreen.SetRow(2, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceGreen.SetRow(3, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceBlue.SetRow(0, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceBlue.SetRow(1, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceBlue.SetRow(2, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceBlue.SetRow(3, GetZeroVector4::s_zero);
}
