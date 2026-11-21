namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    static void* GetOrigin();
    struct UnitW {
        static Vector4f s_vector;
        static unsigned s_guard;
    };
};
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

namespace Graphics {
class ISceneInstance {
public:
    char pad0[0x64];
    Renderer::LightSubsetLayout* layout;
};
}



namespace Renderer {
class LightManagerDefault {
public:
    int pad0[2];
    Graphics::ISceneInstance* scene;
    int pad1[0x2d];
    Math::Vector4f shadowDirection;
    bool GetSun(float* outDirection, float* outLevelColour, float* outFigureColour, unsigned char* outOccludable);
};
}

// FUNCTION: 0x004625D0
bool Renderer::LightManagerDefault::GetSun(float* outDirection, float* outLevelColour, float* outFigureColour, unsigned char* outOccludable)
{
    bool result = false;
    LightSubsetLayout* layout = scene->layout;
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
            *(Math::Vector4f*)outLevelColour = *(Math::Vector4f*)Math::Vector4f::GetOrigin();
            *(Math::Vector4f*)outFigureColour = *(Math::Vector4f*)Math::Vector4f::GetOrigin();
            *outOccludable = 0;
            result = true;
        }
    }
    if (!result) {
    if ((Math::Vector4f::UnitW::s_guard & 1) == 0) {
        Math::Vector4f::UnitW::s_guard = Math::Vector4f::UnitW::s_guard | 1;
        Math::Vector4f::UnitW::s_vector.x = 0.0f;
        Math::Vector4f::UnitW::s_vector.y = 0.0f;
        Math::Vector4f::UnitW::s_vector.z = 0.0f;
        Math::Vector4f::UnitW::s_vector.w = 1.0f;
    }
    if (outDirection != &Math::Vector4f::UnitW::s_vector.x) {
        *(Math::Vector4f*)outDirection = Math::Vector4f::UnitW::s_vector;
    }
    *(Math::Vector4f*)outFigureColour = *(Math::Vector4f*)Math::Vector4f::GetOrigin();
    *(Math::Vector4f*)outLevelColour = *(Math::Vector4f*)outFigureColour;
    *outOccludable = 0;
    }
    return result;
}
