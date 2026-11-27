#include "SpeedTree.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Math/VectorUA4f.h"
#include <math.h>

namespace Math {
void __cdecl FloatsToHalfFloats(unsigned short *dest, const float *source,
                                unsigned int count);
}
// FUNCTION: 0x0052BE60
void __cdecl SpeedTree::PackVec3ToHalf4(void *dst, void *src, int count) {
  if (count > 0) {
    do {
      Math::Float4 v;
      v.x = ((float *)src)[0];
      v.y = ((float *)src)[1];
      v.z = ((float *)src)[2];
      v.w = 1.0f;
      Math::FloatsToHalfFloats((unsigned short *)dst, (float *)&v, 4);
      dst = (char *)dst + 8;
      src = (char *)src + 12;
    } while (--count != 0);
  }
}

// FUNCTION: 0x0052BFA0
void __stdcall SpeedTree::EnsureSptExtension(ECBase::ECString &path) {
  ECBase::ECString lower = path.ToLowerAscii();
  if (lower.Find(L".spt", 0) == -1)
    path.append(L".spt");
}

// FUNCTION: 0x0052C040
void __stdcall SpeedTree::ScaleExtent(float *colors, float scale) {
  if (colors) {
    colors[3] = scale * colors[3];
    colors[4] = scale * colors[4];
    colors[5] = scale * colors[5];
  }
}

// FUNCTION: 0x0052D6D0
void SpeedTree::SetLightDirection(const float *param_1) {
  struct __declspec(align(16)) VectorStorage {
    Vector3 xyz;
    float w;
  };
  VectorStorage in;
  in.xyz.x = param_1[0];
  in.xyz.y = param_1[1];
  in.xyz.z = param_1[2];
  VectorStorage out;
  Vector3 *n = Vector3::Normalized(&out.xyz, &in.xyz);
  *(__m128 *)&in = *(__m128 *)n;
  LightDirection.Set(in.xyz.x, in.xyz.y, in.xyz.z, 1.0f);
  float az = (float)atan2((double)LightDirection.y, (double)LightDirection.x);
  LightAzimuth = az * 57.29582595825195;
  float el = (float)asin((double)LightDirection.z);
  LightElevation = -el * 57.29582595825195;
}

// FUNCTION: 0x0052D780
void __cdecl SpeedTree::SetShaderMatrices(void *matrixA, void *matrixB,
                                          void *matrixC) {
  __m128 *a = (__m128 *)matrixA;
  __m128 *b = (__m128 *)matrixB;
  __m128 *c = (__m128 *)matrixC;
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[0]) = a[0];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[1]) = a[1];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[2]) = a[2];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[3]) = a[3];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[4]) = b[0];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[5]) = b[1];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[6]) = b[2];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[7]) = b[3];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[8]) = c[0];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[9]) = c[1];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[10]) = c[2];
  *reinterpret_cast<__m128 *>(&s_lightProbeIrradiance[11]) = c[3];
}

// FUNCTION: 0x0052EA80
void __cdecl SpeedTree::GetShaderMatrices(
    ECBase::ECDynArray<Math::VectorUA4f> *dest) {
  (&(*dest)[0])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[0]));
  (&(*dest)[1])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[1]));
  (&(*dest)[2])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[2]));
  (&(*dest)[3])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[3]));
  (&(*dest)[4])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[4]));
  (&(*dest)[5])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[5]));
  (&(*dest)[6])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[6]));
  (&(*dest)[7])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[7]));
  (&(*dest)[8])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[8]));
  (&(*dest)[9])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[9]));
  (&(*dest)[10])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[10]));
  (&(*dest)[11])
      ->Math::VectorUA4f::VectorUA4f(
          &Math::VectorUA4f(&s_lightProbeIrradiance[11]));
}

// FUNCTION: 0x0052ED30
void __cdecl SpeedTree::GetInstanceLeafAngles(
    GraphicsStructures::SpeedTreeInstance *instance, void **outData,
    unsigned int *outSize) {
  GraphicsStructures::SpeedTreeLibrary *library =
      static_cast<GraphicsStructures::SpeedTreeLibrary *>(
          instance->model->library);
  *outData = &library->leafAngles[instance->slotIndex][0];
  *outSize = 0x140;
}

// FUNCTION: 0x00532A10
void GraphicsStructures::SpeedTreeLibrary::UpdateModels() {
  SpeedTreeModel **end;
  SpeedTreeModel **begin;
  models.GetRange(&begin, &end);
  for (SpeedTreeModel **model = begin; model < end; ++model) {
    (*model)->UpdateShaderConstants();
  }
}
