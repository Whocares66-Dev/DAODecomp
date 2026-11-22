#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Math {
namespace {
namespace Vector4f {
    void* GetOrigin();
    namespace UnitW {
        extern Vec4 s_vector;
        extern unsigned s_guard;
    }
}
namespace SunVector = Vector4f;
}
}

namespace Renderer {
class LightSubsetLayout {
public:
    int pad0[0x1f];
    int mode;
    int pad1[13];
    unsigned levelColour[4];
    unsigned figureColour[4];
    int pad2[3];
    unsigned direction[3];
    int pad3[1];
    unsigned char occludable;
};
}

namespace Renderer {
class LightManagerDefault {
public:
    int pad0[2];
    Graphics::ISceneInstance* scene;
    int pad1[0x2d];
    Vec4 shadowDirection;
    bool GetSun(float* outDirection, float* outLevelColour, float* outFigureColour, unsigned char* outOccludable);
};
}

// FUNCTION: 0x004625D0
bool Renderer::LightManagerDefault::GetSun(float* outDirection, float* outLevelColour, float* outFigureColour, unsigned char* outOccludable)
{
    bool result = false;
    LightSubsetLayout* layout = static_cast<LightSubsetLayout*>(scene->layout);
    if (layout != 0) {
        if (layout->mode == 1) {
            unsigned* d = (unsigned*)outDirection;
            d[0] = layout->direction[0];
            d[1] = layout->direction[1];
            unsigned d2 = layout->direction[2];
            outDirection[3] = 1.0f;
            d[2] = d2;
            unsigned* lc = (unsigned*)outLevelColour;
            lc[0] = layout->levelColour[0];
            lc[1] = layout->levelColour[1];
            lc[2] = layout->levelColour[2];
            lc[3] = layout->levelColour[3];
            unsigned* fc = (unsigned*)outFigureColour;
            fc[0] = layout->figureColour[0];
            fc[1] = layout->figureColour[1];
            fc[2] = layout->figureColour[2];
            fc[3] = layout->figureColour[3];
            *outOccludable = layout->occludable;
            result = true;
        }
        else if (layout->mode == 2) {
            unsigned* d = (unsigned*)outDirection;
            d[0] = *(unsigned*)&shadowDirection.x;
            d[1] = *(unsigned*)&shadowDirection.y;
            unsigned d2 = *(unsigned*)&shadowDirection.z;
            outDirection[3] = 1.0f;
            d[2] = d2;
            *(Vec4*)outLevelColour = *(Vec4*)Math::SunVector::GetOrigin();
            *(Vec4*)outFigureColour = *(Vec4*)Math::SunVector::GetOrigin();
            *outOccludable = 0;
            result = true;
        }
    }
    if (!result) {
    if ((Math::SunVector::UnitW::s_guard & 1) == 0) {
        Math::SunVector::UnitW::s_guard = Math::SunVector::UnitW::s_guard | 1;
        Math::SunVector::UnitW::s_vector.x = 0.0f;
        Math::SunVector::UnitW::s_vector.y = 0.0f;
        Math::SunVector::UnitW::s_vector.z = 0.0f;
        Math::SunVector::UnitW::s_vector.w = 1.0f;
    }
    if (outDirection != &Math::SunVector::UnitW::s_vector.x) {
        *(Vec4*)outDirection = Math::SunVector::UnitW::s_vector;
    }
    *(Vec4*)outFigureColour = *(Vec4*)Math::SunVector::GetOrigin();
    *(Vec4*)outLevelColour = *(Vec4*)outFigureColour;
    *outOccludable = 0;
    }
    return result;
}
