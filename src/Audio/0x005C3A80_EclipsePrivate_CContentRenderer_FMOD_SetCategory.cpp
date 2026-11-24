#include <math.h>
#include "EclipsePrivate/CContentRenderer.h"
#include "EclipsePrivate/CategoryData.h"

namespace EclipsePrivate {
// the duck settings a named category takes, and its children with it: the gain only lowers, the pitch keeps the larger
// absolute offset
static __forceinline void ApplyCategory(CategoryData* cat, const float* gain, const float* volume, const float* pitch)
{
    if (gain && cat->duckVolume > *gain) cat->duckVolume = *gain;
    if (volume) cat->pitch = *volume;
    if (pitch && (float)fabs(cat->duckPitch) < (float)fabs(*pitch)) cat->duckPitch = *pitch;
}

class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual bool SetCategory(const ECBase::ECString&, const float*, const float*, const float*);
};

// FUNCTION: 0x005C3A80
bool CContentRenderer_FMOD::SetCategory(const ECBase::ECString& name, const float* gain, const float* volume,
                                        const float* pitch)
{
    if (name.empty()) {
        WStringMap<CategoryData*>::Iterator cur;
        g_audioCategoryTable.Begin(cur);
        while (cur.valid) {
            CategoryData* cat = g_audioCategoryTable.Value(cur);
            if (gain) cat->duckVolume = *gain;
            if (volume) cat->pitch = *volume;
            if (pitch) cat->duckPitch = *pitch;
            g_audioCategoryTable.Next(cur);
        }
        return true;
    }
    // assigned, not initialised: the second lookup's result is copied out of its temporary into registers (the first
    // lookup's result is not used; the exe makes both calls)
    WStringMap<CategoryData*>::FindResult result;
    g_audioCategoryTable.Find(name);
    result = g_audioCategoryTable.Find(name);
    if (result.found) {
        CategoryData* cat = result.it->second;
        ApplyCategory(cat, gain, volume, pitch);
        if (cat->children) {
            WStringMap<CategoryData*>::Iterator child;
            cat->children->Begin(child);
            while (child.valid) {
                ApplyCategory(cat->children->Value(child), gain, volume, pitch);
                cat->children->Next(child);
            }
        }
        return true;
    }
    return false;
}
}
