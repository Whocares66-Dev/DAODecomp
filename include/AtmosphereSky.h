#pragma once
// AtmosphereSky: sky/atmosphere scattering parameters, the shader constants derived from them, and the object that
// owns the block (sizeof 0x180). One class: the constructor (0x00538370) builds the Point4f members inline next to
// owner and calls SetDefaults on itself, and operator= (0x00538490) copies every member through +0x170 in one
// function; SetDefaults (0x0055C910) and Recompute (0x0055BFA0) never reach past +0x16C.
#include "Math/Matrix4x4f.h"
#include "Math/Point4f.h"

namespace EC
{
class ChunkManager;
}

namespace Graphics
{
class ISceneInstance;
}

class AtmosphereSky
{
  public:
    AtmosphereSky(Graphics::ISceneInstance *owner);        // 0x00538370
    AtmosphereSky &operator=(const AtmosphereSky &source); // 0x00538490
    void SetDefaults(int preset);                          // 0x0055C910
    void Recompute(EC::ChunkManager *layout, float time, float airIndex, float molecularDensity,
                   float scatteringParameter); // 0x0055BFA0

    // An RGB triple, set as a unit from the first three floats of a colour or vector.
    struct Rgb
    {
        float r, g, b;

        void Set(const float *rgb)
        {
            r = rgb[0];
            g = rgb[1];
            b = rgb[2];
        }
    };

    Rgb fogColor; // +0x00
    float m0c, m10, m14, m18, m1c, m20, m24;
    Rgb sunColor; // +0x28
    float m34, m38, m3c;
    float m40, m44, m48, m4c, m50, m54, m58, m5c, m60, m64;
    Rgb cloudColor; // +0x68
    float m74, m78, m7c;
    float m80;
    int dirty;
    float m88;
    int pad8c;
    Math::Point4f v90, va0, vb0, vc0, vd0, ve0, vf0, v100, v110; // (0, 0, 0, 1) each: the constructor 0x00538370
    Math::Matrix4x4f skyMatrix;                                  // +0x120
    Math::Point4f v160;
    Graphics::ISceneInstance *owner; // +0x170
};
