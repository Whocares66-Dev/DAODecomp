#pragma once

#include "ECBase/ECDynArray.h"
namespace GraphicsStructures
{
class SpeedTreeInstance;
}

class Quaternion;
namespace Graphics
{
class ICamera;
}
struct Vector3;
namespace ECBase
{
class ECString;
}
namespace Math
{
class VectorUA4f;
struct Float4;
} // namespace Math

// Engine-side SpeedTree operations shared by the forest, library, and renderer.
namespace SpeedTree
{
void __cdecl PackVec3ToHalf4(void *destination, void *source,
                             int count);                   // 0x0052BE60
void SetAllocator();                                       // 0x0052BF80
void SetCameraAndLodFactor(Graphics::ICamera *camera);     // 0x0052E8F0
void UpdateCameraAngles();                                 // 0x0052D810
void __stdcall EnsureSptExtension(ECBase::ECString &path); // 0x0052BFA0

void __stdcall ScaleExtent(float *colors, float scale); // 0x0052C040
void SetLightDirection(const float *direction);         // 0x0052D6D0
void __cdecl SetShaderMatrices(void *matrixA, void *matrixB,
                               void *matrixC); // 0x0052D780
Quaternion *QuaternionFromAngles(Quaternion *out, float x, float y,
                                 float z);                                         // 0x0052E6D0
void __cdecl GetShaderMatrices(ECBase::ECDynArray<Math::VectorUA4f> *destination); // 0x0052EA80
void __cdecl GetInstanceLeafAngles(GraphicsStructures::SpeedTreeInstance *instance, void **outData,
                                   unsigned int *outSize); // 0x0052ED30

// The caller passes the array in ECX and the point on the stack. EDX is unused.
void __fastcall SortInstancesFarToNear(ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> &instances, void *,
                                       const Vector3 &point); // 0x005338B0

extern Math::VectorUA4f s_lightProbeIrradiance[12];
extern Math::VectorUA4f LightDirection;
extern Math::VectorUA4f LightDiffuse; // 0x00C31728 (EC::ChunkManager::LoadTrees
                                      // copies the sun's colour into it)
extern float LightAzimuth;
extern float LightElevation;
extern float s_lodFactorSquared;
extern float s_lodNearDistanceSq;
extern float s_lodFarDistanceSq;

} // namespace SpeedTree
