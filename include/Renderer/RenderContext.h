#pragma once
#include "Math/Vector4f.h"

#include <xmmintrin.h>
#include <stdlib.h>

using Math::Vector4f;

class ProbeSource;

namespace GraphicsStructures
{
class SpeedTreeInstance;
}

namespace Renderer
{
class RenderContext
{
  public:
    int *GetViewMatrix();
    void SetCurrentShaderParam(void *param);
    int GetCurrentShaderParam();
    void *GetCameraPosition();
    void SetViewMatrix(void *matrix);
    RenderContext();
    __m128 projection[4];                                     // +0x0 own, 1 files [type?]; also: float[16] projection
                                                              // (structs.csv, 1 files); overlapped by weaker: ? flags
                                                              // +0x1C
    __m128 objectMatrix[4];                                   // +0x40 own, 1 files; also: float[16] objectMatrix
                                                              // (structs.csv, 1 files)
    __m128 partMatrix[4];                                     // +0x80 own, 1 files; also: float[16] partMatrix
                                                              // (structs.csv, 1 files)
    float ambientColor[4];                                    // +0xC0
    Vector4f externalColor;                                   // +0xD0 own, 1 files; also: float[4] externalColor
                                                              // (structs.csv, 1 files)
    float flipbookCoord;                                      // +0xE0 own, 1 files
    void *drawnObject;                                        // +0xE4 own, 1 files
    ProbeSource *probe;                                       // +0xE8 own, 2 files
    GraphicsStructures::SpeedTreeInstance *speedTreeInstance; // +0xEC
    union {
        __m128 viewMatrix[4];
        __m128 viewRows[4];
    }; // +0xF0
    Math::Vector4f cameraPos; // +0x130 own, 1 files; also: int[4] unk130 (own, 1 files)
    bool cameraPositionValid; // +0x140
    char pad_0141[0x3];       // +0x141 unproven
    void *currentShaderParam; // +0x144
};
} // namespace Renderer
