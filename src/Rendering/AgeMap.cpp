#include "GraphicsStructures/AgeMapKey.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Gff4/StructReader.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include <math.h>
#include <string.h>
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "Math/Vector3.h"

template __declspec(noinline) unsigned int std::vector<GraphicsStructures::AgeMapKey>::size() const;

// FUNCTION: 0x00560620
void GraphicsStructures::ObjectNodeEmitterBlueprint::PrepareAgeMap(ECBase::ECDynArray<AgeMapKey> *ageMap)
{
    (*ageMap)[0].inverseGapFromPrevious = 0.0f;
    (*ageMap)[0].scaleX *= 0.5;
    (*ageMap)[0].scaleY *= 0.5;
    unsigned int i = 1;
    if (ageMap->size() > i)
    {
        do
        {
            AgeMapKey *a = &(*ageMap)[i];
            AgeMapKey *b = &(*ageMap)[i - 1];
            AgeMapKey *c = &(*ageMap)[i];
            c->inverseGapFromPrevious = (float)(1.0 / (a->percentLifeElapsed - b->percentLifeElapsed));
            (*ageMap)[i].scaleX *= 0.5;
            (*ageMap)[i].scaleY *= 0.5;
            ++i;
        } while (i < ageMap->size());
    }
}

// FUNCTION: 0x005607C0
void GraphicsStructures::ObjectNodeEmitterBlueprint::EvaluateAgeMap(Math::PointUA4f &outRgba, float *outScaleX,
                                                                    float *outScaleY,
                                                                    ECBase::ECDynArray<AgeMapKey> *ageMap, float t,
                                                                    const Math::PointUA4f &colourMul, float mulX,
                                                                    volatile float mulY, float size)
{
    unsigned upperIndex = ageMap->InlineSize();
    unsigned count = upperIndex;
    for (unsigned i = 0; i < upperIndex; ++i)
    {
        AgeMapKey *key = &(*ageMap)[i];
        if (t < key->percentLifeElapsed)
        {
            upperIndex = i;
            break;
        }
    }

    if (upperIndex != 0 && upperIndex != count)
    {
        AgeMapKey *upper = &(*ageMap)[upperIndex];
        AgeMapKey *lower = &(*ageMap)[upperIndex - 1];
        float upperWeight = (t - lower->percentLifeElapsed) * upper->inverseGapFromPrevious;
        float lowerWeight = 1.0f - upperWeight;
        float lowerAlpha = lower->color.w;
        float upperAlpha = upper->color.w;
        float lowerBlue = lower->color.z;
        volatile float upperBlue = upper->color.z;
        float lowerGreen = lower->color.y;
        float upperGreen = upper->color.y;
        outRgba.x = upper->color.x * upperWeight + lowerWeight * lower->color.x;
        outRgba.y = upperGreen * upperWeight + lowerGreen * lowerWeight;
        outRgba.z = lowerBlue * lowerWeight + upperBlue * upperWeight;
        outRgba.w = upperAlpha * upperWeight + lowerAlpha * lowerWeight;
        *outScaleX = upper->scaleX * upperWeight + lower->scaleX * lowerWeight;
        *outScaleY = lowerWeight * lower->scaleY + upper->scaleY * upperWeight;
    }
    else
    {
        if (upperIndex == count)
            --upperIndex;
        AgeMapKey *key = &(*ageMap)[upperIndex];
        outRgba = key->color;
        *outScaleX = key->scaleX;
        *outScaleY = key->scaleY;
    }

    outRgba.x = colourMul.x * outRgba.x;
    outRgba.y = colourMul.y * outRgba.y;
    outRgba.z = colourMul.z * outRgba.z;
    outRgba.w = colourMul.w * outRgba.w;
    volatile float &scaleX = *outScaleX;
    *outScaleX = scaleX * mulX;
    *outScaleY = mulY * *outScaleY;
    *outScaleX = size * scaleX;
    *outScaleY = size * *outScaleY;
}

namespace GraphicsStructures
{
bool __stdcall ReadAgeMapElement(Gff4::StructReader *volatile reader, AgeMapKey *element);
}
// FUNCTION: 0x0058D0A0
bool __stdcall GraphicsStructures::ReadAgeMapElement(Gff4::StructReader *volatile reader, AgeMapKey *element)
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
        Vector3 *u = ((Vector3 *)&Vector3f::UnitX());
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

// FUNCTION: 0x00561E30
void ObjectNodeEmitterBlueprint::FinishLoading()
{
    Math::Vector4f unitNormal, zero(0.0f, 0.0f, 0.0f), edgeAB, edgeCB, faceOrVertexNormal;

    this->PrepareAgeMap(&unk1D4);
    if (splat.width > 0.0f)
        this->PrepareAgeMap(&splat.list);
    if (!unk170 && (flags131 & 8))
        flags131 &= ~8;
    if ((flags131 & 128) && !(flags131 & 64))
        flags131 &= ~128;
    if (!spawnVolume || !spawnVolume->vf04())
        return;

    SpawnVolumeMesh *mesh = static_cast<SpawnVolumeMesh *>(spawnVolume);
    unsigned triangles = mesh->tris.InlineSize();
    unsigned vertices = mesh->verts.size;
    if (!(triangles > 0 && vertices > 0))
        return;

    mesh->normals.SetSize(vertices);
    Array<Math::Vector4f> faceNormals(0);
    ECBase::ECDynArray<ECBase::ECDynArray<unsigned> > adjacency(0);
    faceNormals.SetSize(triangles);
    adjacency.resize(vertices);

    for (unsigned i = 0; i < triangles; ++i)
    {
        const TriangleIndices16 *t = mesh->GetTriangle(i);
        unsigned ia = t->unk0;
        unsigned ib = t->unk2;
        unsigned ic = t->unk4;
        adjacency[ia].FindOrAppend(i);
        adjacency[ib].FindOrAppend(i);
        adjacency[ic].FindOrAppend(i);

        Array<Math::Vector4f> &positions = mesh->verts;
        edgeAB.v = _mm_sub_ps(positions[ia].v, positions[ib].v);
        edgeCB.v = _mm_sub_ps(positions[ic].v, positions[ib].v);
        CrossEdges(faceOrVertexNormal, edgeCB, edgeAB);
        faceNormals[i].v = Vector3::Normalized(&unitNormal, &faceOrVertexNormal)->v;
    }

    for (unsigned i = 0; i < mesh->verts.size; ++i)
    {
        faceOrVertexNormal.v = zero.v;
        for (unsigned j = 0; j < adjacency[i].size(); ++j)
            faceOrVertexNormal.v = _mm_add_ps(faceOrVertexNormal.v, faceNormals[adjacency[i][j]].v);
        reinterpret_cast<Vector3 *>(&mesh->normals[i])
            ->FromVector4Homogeneous(reinterpret_cast<Math::VectorUA4f *>(&edgeCB)->SetFromVector3W(
                &Vector3::Normalized(&unitNormal, &faceOrVertexNormal)->x, 0.0f));
    }
}
} // namespace GraphicsStructures
