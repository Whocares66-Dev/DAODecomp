#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/ModelHierarchyReader.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Gff4/StructReader.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include <math.h>
#include <string.h>
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"

template __declspec(noinline) unsigned int std::vector<GraphicsStructures::AgeMapKey>::size() const;

// FUNCTION: 0x0058D0A0
bool GraphicsStructures::ModelHierarchyReader::ReadAgeMapElement(Gff4::StructReader *volatile reader,
                                                                 AgeMapKey *element)
{
    Gff4::StructReader *self = reader;
    float def0 = 0.0f;
    Math::Float4 vec;
    Math::Float4 buf;
    void *f1 = ((Gff4::TemplateView *)self->GetTemplateView(&vec.x))->FindFieldById(0x1798);
    element->percentLifeElapsed = self->ReadFloat(f1, &def0);
    *(float *)&reader = 0.0f;
    void *f2 = ((Gff4::TemplateView *)self->GetTemplateView(&vec.x))->FindFieldById(0x1799);
    element->scaleX = self->ReadFloat(f2, (float *)&reader);
    *(float *)&reader = 0.0f;
    void *f3 = ((Gff4::TemplateView *)self->GetTemplateView(&vec.x))->FindFieldById(0x179a);
    element->scaleY = self->ReadFloat(f3, (float *)&reader);
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    vec.w = 0.0f;
    Math::Float4 *p = (Math::Float4 *)self->ReadVector4ById(&buf, 0x179b, &vec);
    memcpy((void *)&element->color, p, sizeof(*p));
    return true;
}

template <> inline __declspec(noinline) int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &value)
{
    std::vector<unsigned int>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return (int)(it - this->begin());
}

template <> inline __declspec(noinline) int ECBase::ECDynArray<unsigned int>::FindOrAppend(const unsigned int &value)
{
    int index = IndexOf(value);
    if (index != -1)
    {
        return index;
    }
    int result = this->RawFirst() == 0 ? 0 : (int)(this->RawLast() - this->RawFirst());
    this->push_back(value);
    return result;
}

inline __declspec(noinline) Math::Vector4f *Vector3::Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        const Vector3f *u = &Vector3f::UnitX();
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

namespace GraphicsStructures
{
template <> Array<Math::Vector4f>::~Array() throw();

template <> inline __declspec(noinline) Math::Vector4f &Array<Math::Vector4f>::operator[](unsigned int index)
{
    return data[index];
}

static __forceinline void CrossEdges(Math::Vector4f &faceOrVertexNormal, const Math::Vector4f &edgeCB,
                                     const Math::Vector4f &edgeAB)
{
    const float &qy = edgeCB.y, &pz = edgeAB.z;
    const float &qz = edgeCB.z, &py = edgeAB.y;
    const float &px = edgeAB.x, &qx = edgeCB.x;
    faceOrVertexNormal.x = qy * pz - qz * py;
    faceOrVertexNormal.y = qz * px - qx * pz;
    faceOrVertexNormal.z = qx * py - qy * px;
}

} // namespace GraphicsStructures
