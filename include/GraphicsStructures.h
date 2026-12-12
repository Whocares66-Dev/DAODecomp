#pragma once

// Free functions defined in GraphicsStructures.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase
namespace Graphics
{
class Batch;
} // namespace Graphics
namespace Graphics
{
class GraphicsDriver;
} // namespace Graphics
namespace Graphics
{
class IBaseObject;
} // namespace Graphics
namespace GraphicsStructures
{
class Font;
} // namespace GraphicsStructures
namespace GraphicsStructures
{
class ObjectNode;
} // namespace GraphicsStructures
namespace GraphicsStructures
{
class ObjectNodeBlueprint;
} // namespace GraphicsStructures
namespace Math
{
class Vector4f;
} // namespace Math
namespace Math
{
class VectorUA4f;
} // namespace Math

namespace GraphicsStructures
{
void AddNodeTreeRenderFlags(ObjectNode *, unsigned int);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
::Graphics::Batch * CreateBoxDeviceMesh(float *, float *);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void SetNodeTreeMaterialName(ObjectNodeBlueprint *, const ::ECBase::ECString &);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void SetColor(::Graphics::IBaseObject *, const ::Math::VectorUA4f *);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void SetPrimitiveMaterial(::Graphics::IBaseObject *, bool, bool);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void BuildCircleVertices(const float *, float, int, float *);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void SetNodeTreeFloatParameter(ObjectNode *, const ::ECBase::ECString &, float);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void SetNodeTreeParameter(ObjectNode *, const ::ECBase::ECString *, const ::Math::VectorUA4f *);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void AdvanceFrameStamp();
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void ShutdownPrimitives();
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void InitializePrimitives(::Graphics::GraphicsDriver *, Font *, int);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
::Graphics::IBaseObject * CreateBoxPrimitive(const ::Math::Vector4f *, const ::Math::Vector4f *, bool, int, bool, bool, float);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void SetPrimitiveColor(const ::Math::VectorUA4f *);
} // namespace GraphicsStructures

namespace GraphicsStructures
{
void SetPrimitiveMaterialFlags(bool, bool);
} // namespace GraphicsStructures
