#pragma once
// FacialAnimation::IFaceAnimatableNode: GraphicsStructures::ObjectNode's third
// base (at +8). Its slots, from ObjectNode's table for this base:
// - GetOrCreateVector4ArrayParameter 0x0055F080: ret 4, one parameter, the
// parameter name (an engine string); returns
//   the material instance's ECDynArray<Math::VectorUA4f>*, creating it with one
//   zero element.
// - SetVector4ArrayParameter 0x0055DCB0: ret 8, the name and the values, passed
// on to MaterialObjectInstance (whose
//   parameter types are not settled yet: void*); returns the material's array
//   or 0 without a material.
class Quaternion;
namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
} // namespace ECBase
namespace Math
{
class VectorUA4f;
class Vector4f;
} // namespace Math

namespace FacialAnimation
{
class IFaceAnimatableNode
{
  public:
    typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;
    virtual ~IFaceAnimatableNode()
    {
    } // inline; 0x0055DD40 is its out-of-line copy (see IFaceAnimatableNode.cpp)
    virtual void SetFaceFXTransform(const Quaternion &, const Math::Vector4f &, const Math::Vector4f &) = 0;
    virtual Vector4Array *GetOrCreateVector4ArrayParameter(const ECBase::ECString &name) = 0;
    virtual Vector4Array *SetVector4ArrayParameter(const ECBase::ECString *name, Vector4Array *values) = 0;
};
} // namespace FacialAnimation
