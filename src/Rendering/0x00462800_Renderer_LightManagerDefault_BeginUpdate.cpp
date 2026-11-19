namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace Renderer {
class LightList {
public:
    int pad0[6];
    void RefreshBrightness();
};

class LightManagerDefault {
public:
    int pad0[3];
    LightList levelDynamic;
    LightList levelStatic;
    int pad1[45];
    Math::Vector4f sunDirection;
    Math::Vector4f sunColorLevel;
    Math::Vector4f sunColorFigures;
    bool sunOccludable;
    void GetSun(Math::Vector4f* dir, Math::Vector4f* level, Math::Vector4f* figures, bool* occludable);
    void BeginUpdate(void* unused1, void* unused2);
};
}

// FUNCTION: 0x00462800
void Renderer::LightManagerDefault::BeginUpdate(void* unused1, void* unused2)
{
    GetSun(&sunDirection, &sunColorLevel, &sunColorFigures, &sunOccludable);
    levelDynamic.RefreshBrightness();
    levelStatic.RefreshBrightness();
}
