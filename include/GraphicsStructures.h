#pragma once

#include "Math/Vector3f.h"
#include <vector>

namespace ECBase
{
template <class T> class ECDynArray;
} // namespace ECBase

namespace Graphics
{
class Batch;
class GraphicsDriver;
class IBaseObject;
} // namespace Graphics

namespace Math
{
class Vector4f;
class VectorUA4f;
} // namespace Math

namespace GraphicsStructures
{
class Font;

void SetPrimitiveColor(const ::Math::VectorUA4f *colour);                        // 0x00555890
void SetPrimitiveMaterialFlags(bool wireframe, bool isDynamic);                  // 0x00556050
void SetColor(::Graphics::IBaseObject *object, const ::Math::VectorUA4f *color); // 0x00556170

::Graphics::Batch *CreateSphereDeviceMesh(const ::Math::Vector4f *centre, float radius, int segments); // 0x005568C0
::Graphics::Batch *CreateBoxDeviceMesh(float *corner0, float *corner1);                                // 0x00556A40

void ShutdownPrimitives();                                                               // 0x00556C50
void InitializePrimitives(::Graphics::GraphicsDriver *device, Font *font, int segments); // 0x005590E0

::Graphics::IBaseObject *CreateBoxPrimitive(const ::Math::Vector4f *corner, const ::Math::Vector4f *size, bool physics,
                                            int collisionMask, bool collisionResponse, bool isDynamic,
                                            float density); // 0x00559260
::Graphics::IBaseObject *CreateTriangleMeshPrimitive(int primitiveType, std::vector<float> *points,
                                                     ::ECBase::ECDynArray<unsigned int> *colours,
                                                     bool physics); // 0x00559620
::Graphics::IBaseObject *CreatePolygonPrimitive(const Vector3f *lines, unsigned int lineCount,
                                                const Vector3f *triangles, int triangleCount,
                                                const ::Math::Vector4f *triangleColor,
                                                const ::Math::Vector4f *lineColor); // 0x00559BE0

void AdvanceFrameStamp(); // 0x00559D40
} // namespace GraphicsStructures
