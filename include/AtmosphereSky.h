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
    void Recompute(EC::ChunkManager *layout, float fogBlend, float airIndex, float molecularDensity,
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

    // ReadAtmosphere (0x005D00B0) stores the GFF4 atmosphere, cloud and moon fields here.
    Rgb fogColor;                                                // +0x00
    float fogIntensity;                                          // +0x0C
    float fogCap;                                                // +0x10
    float fogZenith;                                             // +0x14
    float m18;                                                   // +0x18
    float fogWaterIntensity;                                     // +0x1C
    float fogWaterCap;                                           // +0x20
    float fogTacticalMultiplier;                                 // +0x24
    Rgb sunColor;                                                // +0x28
    float sunIntensity;                                          // +0x34
    float turbidity;                                             // +0x38
    float earthReflectance;                                      // +0x3C
    float mieMultiplier;                                         // +0x40
    float rayleighMultiplier;                                    // +0x44
    float distanceMultiplier;                                    // +0x48
    float atmosphereAlpha;                                       // +0x4C
    float phaseEccentricity;                                     // +0x50
    float cloudDensity;                                          // +0x54
    float cloudSharpness;                                        // +0x58
    float cloudDepth;                                            // +0x5C
    float cloudRangeMultiplier1;                                 // +0x60
    float cloudRangeMultiplier2;                                 // +0x64
    Rgb cloudColor;                                              // +0x68
    float moonScale;                                             // +0x74
    float moonAlpha;                                             // +0x78
    float moonRotation;                                          // +0x7C
    float moonCloudAlpha;                                        // +0x80
    int dirty;                                                   // +0x84
    float lastFogBlend;                                          // +0x88
    int pad8c;                                                   // +0x8C
    Math::Point4f v90, va0, vb0, vc0, vd0, ve0, vf0, v100, v110; // (0, 0, 0, 1) each: the constructor 0x00538370
    Math::Matrix4x4f skyMatrix;                                  // +0x120
    Math::Point4f v160;
    Graphics::ISceneInstance *owner; // +0x170
};
