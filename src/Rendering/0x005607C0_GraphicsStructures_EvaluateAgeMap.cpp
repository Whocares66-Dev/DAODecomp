#include <GraphicsStructures/AgeMapKey.h>
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures {
    void __stdcall EvaluateAgeMap(Math::PointUA4f& outRgba, float* outScaleX, float* outScaleY,
        ECBase::ECDynArray<AgeMapKey>* ageMap, float t, const Math::PointUA4f& colourMul,
        float mulX, volatile float mulY, float size);
}

// FUNCTION: 0x005607C0
void __stdcall GraphicsStructures::EvaluateAgeMap(Math::PointUA4f& outRgba, float* outScaleX, float* outScaleY,
    ECBase::ECDynArray<AgeMapKey>* ageMap, float t, const Math::PointUA4f& colourMul,
    float mulX, volatile float mulY, float size)
{
    unsigned upperIndex = ageMap->size();
    unsigned count = upperIndex;
    for (unsigned i = 0; i < upperIndex; ++i) {
        AgeMapKey* key = ageMap->GetOrDefault(i);
        if (t < key->percentLifeElapsed) {
            upperIndex = i;
            break;
        }
    }

    if (upperIndex != 0 && upperIndex != count) {
        AgeMapKey* upper = ageMap->GetOrDefault(upperIndex);
        AgeMapKey* lower = ageMap->GetOrDefault(upperIndex - 1);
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
    } else {
        if (upperIndex == count)
            --upperIndex;
        AgeMapKey* key = ageMap->GetOrDefault(upperIndex);
        outRgba = key->color;
        *outScaleX = key->scaleX;
        *outScaleY = key->scaleY;
    }

    outRgba.x = colourMul.x * outRgba.x;
    outRgba.y = colourMul.y * outRgba.y;
    outRgba.z = colourMul.z * outRgba.z;
    outRgba.w = colourMul.w * outRgba.w;
    volatile float& scaleX = *outScaleX;
    *outScaleX = scaleX * mulX;
    *outScaleY = mulY * *outScaleY;
    *outScaleX = size * scaleX;
    *outScaleY = size * *outScaleY;
}
