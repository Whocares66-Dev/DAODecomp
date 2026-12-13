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
namespace ECBase
{
class ECString;
}
namespace Math
{
class Matrix4x4f;
class VectorUA4f;
} // namespace Math

// Engine-side SpeedTree operations shared by the forest, library, and renderer.
namespace SpeedTree
{
void __cdecl PackVec3ToHalf4(unsigned short *destination, const float *source,
                             int count);                   // 0x0052BE60
void SetAllocator();                                       // 0x0052BF80
void SetCameraAndLodFactor(Graphics::ICamera *camera);     // 0x0052E8F0
void UpdateCameraAngles();                                 // 0x0052D810
void __stdcall EnsureSptExtension(ECBase::ECString &path); // 0x0052BFA0

void SetLightDirection(const float *direction); // 0x0052D6D0
void __cdecl SetShaderMatrices(const Math::Matrix4x4f *red, const Math::Matrix4x4f *green,
                               const Math::Matrix4x4f *blue); // 0x0052D780
Quaternion *QuaternionFromAngles(Quaternion *out, float x, float y,
                                 float z);                                         // 0x0052E6D0
void __cdecl GetShaderMatrices(ECBase::ECDynArray<Math::VectorUA4f> *destination); // 0x0052EA80
void __cdecl GetInstanceLeafAngles(GraphicsStructures::SpeedTreeInstance *instance, void **outData,
                                   unsigned int *outSize); // 0x0052ED30

void __cdecl GetInstanceWindMatrices(GraphicsStructures::SpeedTreeInstance *instance, void **outData,
                                     unsigned int *outBytes); // 0x00534E80

extern Math::Matrix4x4f s_lightProbeIrradiance[3];
extern Math::VectorUA4f LightDirection;
extern Math::VectorUA4f LightDiffuse; // 0x00C31728 (EC::ChunkManager::LoadTrees
                                      // copies the sun's colour into it)
extern float LightAzimuth;
extern float LightElevation;
extern float s_lodFactorSquared;
extern float s_lodNearDistanceSq;
extern float s_lodFarDistanceSq;

} // namespace SpeedTree
