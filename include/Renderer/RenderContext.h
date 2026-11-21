#pragma once

#include <xmmintrin.h>
#include <stdlib.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
    static void* __cdecl DivideXYZ(void* out, void* v, float s);
};
}

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

class ProbeSource;

namespace Renderer {
class RenderContext {
public:
    int* GetViewMatrix();
    void SetCurrentShaderParam(void* param);
    int GetCurrentShaderParam();
    void* GetCameraPosition();
    void SetViewMatrix(void* matrix);
    RenderContext();
    __m128 projection[4];  // +0x0 own, 1 files [type?]; also: float[16] projection (structs.csv, 1 files); overlapped by weaker: ? flags +0x1C
    __m128 objectMatrix[4];  // +0x40 own, 1 files; also: float[16] objectMatrix (structs.csv, 1 files)
    __m128 partMatrix[4];  // +0x80 own, 1 files; also: float[16] partMatrix (structs.csv, 1 files)
    int unkC0[4];  // +0xC0 own, 1 files
    Vector4f externalColor;  // +0xD0 own, 1 files; also: float[4] externalColor (structs.csv, 1 files)
    float flipbookCoord;  // +0xE0 own, 1 files
    void* drawnObject;  // +0xE4 own, 1 files
    ProbeSource* probe;  // +0xE8 own, 2 files
    int unkEC;  // +0xEC own, 1 files
    union { __m128 viewMatrix[4]; __m128 viewRows[4]; int unkF0; };  // +0xF0 own, 2 files; also: __m128[4] viewRows (own, 1 files), int unkF0 (own, 1 files), float[16] viewMatrix (structs.csv, 1 files)
    union { Math::Vector4f cameraPos; int unk130[4]; };  // +0x130 own, 1 files; also: int[4] unk130 (own, 1 files)
    bool unk140;  // +0x140 own, 3 files
    char pad_0141[0x3];  // +0x141 unproven
    union { void* currentShaderParam; int unk144; };  // +0x144 own, 2 files; also: int unk144 (own, 1 files)
};
}

