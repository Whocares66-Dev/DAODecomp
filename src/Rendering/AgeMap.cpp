#include "GraphicsStructures/AgeMapKey.h"
#include "Gff4/StructReader.h"
#include "Math/Float4.h"
#include <string.h>
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures
{
void __stdcall EvaluateAgeMap(Math::PointUA4f &outRgba, float *outScaleX, float *outScaleY,
                              ECBase::ECDynArray<AgeMapKey> *ageMap, float t, const Math::PointUA4f &colourMul,
                              float mulX, volatile float mulY, float size);
}

template <> unsigned int std::vector<GraphicsStructures::AgeMapKey>::size() const;

namespace GraphicsStructures
{
void __stdcall PrepareAgeMap(ECBase::ECDynArray<AgeMapKey> *ageMap);
}

// FUNCTION: 0x00560620
void __stdcall GraphicsStructures::PrepareAgeMap(ECBase::ECDynArray<AgeMapKey> *ageMap)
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
void __stdcall GraphicsStructures::EvaluateAgeMap(Math::PointUA4f &outRgba, float *outScaleX, float *outScaleY,
                                                  ECBase::ECDynArray<AgeMapKey> *ageMap, float t,
                                                  const Math::PointUA4f &colourMul, float mulX, volatile float mulY,
                                                  float size)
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
