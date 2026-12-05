// The original translation unit of the object 0x00A3BE40..0x00A3C9E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "CRules.h"
#include "AIEventList.h"
#include "PlaceableStateTable.h"
#include "PooledList.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "MessageRegistry.h"
#include "ConversationData.h"
#include "AmbientDialogEntry.h"
#include "CAmbientDialogManager.h"
#include <xmmintrin.h>
#include "Gff4/StructReader.h"
#include "Quaternion.h"
#include "Stage.h"
#include "Resources.h"
#include "EclipseGame.h"
#include "Gff4/ImageView.h"
#include "ResourceHandle.h"
#include "ECBase/ECDynArray.h"
#include "CutscenePlayer.h"
#include "Map.h"

// The cache's list storage is torn down by the pooled list's destructor
// (0x00A2CDA0), as in AIMaster's destructor.
inline Container12::~Container12()
{
    reinterpret_cast<PooledList *>(this)->~PooledList();
}

static __forceinline PlaceableStateTable *FinishAcquire(PlaceableStateTable *table)
{
    if (table != 0)
        ++table->useCount;
    return table;
}

// From src/Conversation/0x00A3C030_CutsceneShake_FillRandom.cpp
// Candidate for 0x00A3C030 CutsceneShake_FillRandom.

int __cdecl rand();

typedef Map<int, ECBase::ECDynArray<void *> *> TeamMap;

static __forceinline void Accumulate(float *dest, double value)
{
    value += *dest;
    *dest = static_cast<float>(value);
}

// FUNCTION: 0x00A3BE40
PlaceableStateTable *PlaceableStateTableCache::Acquire(const ECBase::ECString *tableName)
{
    AIEventList *list = reinterpret_cast<AIEventList *>(this);
    void *node = list->GetFrontNode();
    PlaceableStateTable *t = 0;
    while (node != 0)
    {
        t = static_cast<PlaceableStateTable *>(list->GetNodeValue(node));
        if (t != 0 && const_cast<ECBase::ECString *>(tableName)->operator==(t->name))
        {
            return FinishAcquire(t);
        }
        list->StepForward(&node);
    }
    t = new PlaceableStateTable(*tableName);
    if (t)
    {
        if (t->stateCount > 0)
        {
            list->PushBack(t);
        }
        else
        {
            delete t;
            t = 0;
        }
    }
    return FinishAcquire(t);
}

// FUNCTION: 0x00A3BF20
void PlaceableStateTableCache::PurgeUnused()
{
    AIEventList *list = reinterpret_cast<AIEventList *>(this);
    void *node = list->GetFrontNode();
    while (node != 0)
    {
        PlaceableStateTable *t = static_cast<PlaceableStateTable *>(list->GetNodeValue(node));
        if (t == 0 || t->useCount != 0)
        {
            list->StepForward(&node);
        }
        else
        {
            delete t;
            list->RemoveNode(node);
            node = list->GetFrontNode();
        }
    }
}

// FUNCTION: 0x00A3BF90
PlaceableStateTableCache::~PlaceableStateTableCache()
{
    AIEventList *list = reinterpret_cast<AIEventList *>(this);
    void *node = list->GetFrontNode();
    while (node != 0)
    {
        PlaceableStateTable *t = static_cast<PlaceableStateTable *>(list->GetNodeValue(node));
        if (t != 0)
        {
            delete t;
        }
        list->StepForward(&node);
    }
}

// FUNCTION: 0x00A3C030
void __cdecl CutsceneShake_FillRandom(float *out, int count)
{
    int i = 0;
    if (0 < count)
    {
        do
        {
            int r = rand();
            int next = i + 1;
            out[i] = (float)((double)r / 16383.5 - 1.0);
            i = next;
        } while (i < count);
    }
}

// From src/Conversation/0x00A3C0C0_CutsceneShake_CosineInterpolate.cpp
// Candidate for 0x00A3C0C0 CutsceneShake_CosineInterpolate.

// FUNCTION: 0x00A3C0C0
float __cdecl CutsceneShake_CosineInterpolate(float a, float b, float x)
{
    x = (float)cos((float)(x * 3.1415927410125732));
    double f = (1.0 - x) * 0.5;
    return (float)(f * b + a * (1.0 - f));
}

// From src/Conversation/0x00A3C110_CutsceneShake_GaussianSmooth.cpp
// FUNCTION: 0x00A3C110
void __cdecl CutsceneShake_GaussianSmooth(int count, int width, float *noise, float *out)
{
    int i = 0;
    float fw = (float)((double)width * 0.009999999776482582);
    if (count > 0)
    {
        int n = width;
        n += width;
        float fn = (float)(width + width);
        do
        {
            float sum = 0.0f;
            int j = i;
            if (j < n)
            {
                int k = width;
                do
                {
                    float t = (float)((double)k * 0.009999999776482582);
                    t = t / fw;
                    t = -(t * t);
                    float e = (float)exp((double)t);
                    sum = e * noise[j] + sum;
                    --k;
                    ++j;
                } while (j < n);
            }
            out[i] = sum / fn;
            ++i;
            ++n;
        } while (i < count);
    }
}

// From src/Conversation/0x00A3C530_CutsceneShake_MakeNoise.cpp
void CutsceneShake_FillRandom(float *, int);

void CutsceneShake_GaussianSmooth(int, int, float *, float *);

void CutsceneShake_MakeOctaveNoise(unsigned int, float, bool, float, int, float, float *, int);

// FUNCTION: 0x00A3C1E0
void __cdecl CutsceneShake_MakeOctaveNoise(unsigned int seed, float frequency, bool correlated, float persistence,
                                           int octaves, float duration, float *table, int count)
{
    srand(seed);
    int *seeds = new int[octaves + 1];
    for (int i = 0; i <= octaves; ++i)
        seeds[i] = rand();
    memset(table, 0, count * sizeof(float));
    for (int k = 0; k <= octaves; ++k)
    {
        srand(seeds[k]);
        float freq = frequency * (float)pow(2.0, k);
        float amp = (float)pow(persistence, k);
        float step = 1.0f / freq;
        int n = (int)(duration / step) + 2;
        float *out = new float[n];
        CutsceneShake_FillRandom(out, n);
        if (correlated)
        {
            float *copy = new float[n];
            memcpy(copy, out, n * sizeof(float));
            for (int j = 1; j < n - 1; ++j)
            {
                const double right = copy[j + 1] * 0.25;
                const double middle = copy[j] * 0.5;
                const double left = copy[j - 1] * 0.25;
                out[j] = left + middle + right;
            }
            out[0] = copy[0] * 0.75 + copy[1] * 0.25;
            out[n - 1] = copy[n - 2] * 0.25 + copy[n - 1] * 0.75;
            delete[] copy;
        }
        for (int j = 0; j < count; ++j)
        {
            float t = (float)(j * 0.009999999776482582);
            int idx = (int)(t / step);
            volatile float value =
                amp * CutsceneShake_CosineInterpolate(out[idx], out[idx + 1], (t - idx * step) / step);
            Accumulate(table + j, value);
        }
        delete[] out;
    }
    delete[] seeds;
}

// FUNCTION: 0x00A3C530
void CutsceneShake_MakeNoise(float start, float stop, unsigned int seed, float frequency, int noiseType,
                             bool correlated, float roughness, float rampIn, float rampOut, float **table,
                             unsigned int *count)
{
    float duration = stop - start;
    int n = 1 - (int)(duration / -0.009999999776482582);
    float *out = new float[n];
    switch (noiseType)
    {
    case 0:
        srand(seed);
        if (!correlated)
            CutsceneShake_FillRandom(out, n);
        else
        {
            int width = (int)(1.0 / (frequency * 0.009999999776482582));
            if (width <= 1)
                width = 1;
            int total = n + width * 2;
            float *noise = new float[total];
            CutsceneShake_FillRandom(noise, total);
            CutsceneShake_GaussianSmooth(n, width, noise, out);
            delete[] noise;
        }
        break;
    case 1:
        CutsceneShake_MakeOctaveNoise(seed, frequency, correlated, 0.0f, 0, duration, out, n);
        break;
    case 2:
        float a = (float)(1.0 / (frequency * 0.009999999776482582));
        float b = (float)log(a);
        float c = (float)log(2.0);
        int octaves = (int)(b / c) + 1;
        if (octaves >= 100)
            octaves = 100;
        else if (octaves <= 3)
            octaves = 3;
        CutsceneShake_MakeOctaveNoise(seed, frequency, correlated, roughness, octaves, duration, out, n);
        break;
    }
    if (rampIn > 0.001)
    {
        for (int i = 0; i < n && i * 0.009999999776482582 < rampIn; ++i)
            out[i] *= (float)((float)(i * 0.009999999776482582) / rampIn);
    }
    if (rampOut > 0.001)
    {
        for (int i = n - 1; i >= 0 && i * 0.009999999776482582 > duration - rampOut; --i)
            out[i] *= (float)((duration - (float)(i * 0.009999999776482582)) / rampOut);
    }
    *count = n;
    *table = out;
}

// From src/Conversation/0x006903A0_ConversationData_RegisterClass.cpp

// From src/Conversation/0x007D2170_Stage_GetBounds.cpp

__declspec(align(16)) struct BoundsVec4
{
    float x, y, z, w;
};

// From src/Conversation/0x007E26E0_CutscenePlayer_CutscenePlayer.cpp

extern float g_shadowRangeOverrideSq;

extern const unsigned int DAT_00AF046C;

class CCArea;

class Conversation;

namespace Gff4
{
class StructReader;

}

namespace Graphics
{
class ISceneInstance;

}

namespace EC
{
namespace Cutscene
{
class Actor;

class Curve;

} // namespace Cutscene

} // namespace EC

// Initialize the position components without changing the homogeneous
// component.
__forceinline float InitializePosition(Math::Vector4f &position)
{
    position.x = 0;
    position.y = 0;
    position.z = 0;
    return 0;
}

static __forceinline void ClearActions(Gff4::ListPtr &actions)
{
    actions.list = 0;
    actions.block = 0;
    actions.imageSize = 0;
}

struct GffImageSpan
{
    unsigned int *data;
    unsigned int size;
};

__forceinline bool ValidImage(const GffImageSpan &image)
{
    return image.data && image.size > 0x1c && image.data[0] == 0x20464647 && image.data[1] == 0x302e3456;
}
