#include <math.h>
#include <stdlib.h>

// From src/Conversation/0x00A3C030_CutsceneShake_FillRandom.cpp
// Candidate for 0x00A3C030 CutsceneShake_FillRandom.

int __cdecl rand();

#include <string.h>

static __forceinline void Accumulate(float *dest, double value)
{
    value += *dest;
    *dest = static_cast<float>(value);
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
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
namespace SmartData
{
class SmartObject
{
  public:
    void *RegisterClass();
};
} // namespace SmartData

class ConversationData : public SmartData::SmartObject
{
  public:
    static int *StaticMessageReceiverType();
    void RegisterClass();
    void RegisterHandler_SelectResponseMessage();
};

// FUNCTION: 0x006903A0
void ConversationData::RegisterClass()
{
    int *p = StaticMessageReceiverType();
    if (*p == -1)
    {
        SmartData::SmartObject::RegisterClass();
        ConversationData *self = (ConversationData *)MessageRegistry::Get();
        self->RegisterHandler_SelectResponseMessage();
        return;
    }
}

// From src/Conversation/0x006FE8A0_CAmbientDialogManager_ResetEntryTimers.cpp
#include <string.h>
#include "AmbientDialogEntry.h" // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();
namespace ECBase
{
template <class K, class V> class ECHashMap
{
  public:
    struct Node
    {
        Node *next;
        Node *prev;
        K first;
        V second;
    };
    struct List
    {
        int unk0;
        Node *head;
        unsigned count;
    };
    struct iterator
    {
        List *owner;
        Node *node;
        iterator(List *o, Node *n) : owner(o), node(n)
        {
        }
        iterator(const iterator &other)
        {
            memcpy((void *)this, &other, sizeof(*this));
        }
        Node *operator->() const
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (node == owner->head)
                _invalid_parameter_noinfo();
            return node;
        }
        iterator &operator++()
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (node == owner->head)
                _invalid_parameter_noinfo();
            node = node->next;
            return *this;
        }
        bool operator!=(const iterator &other) const
        {
            if (!owner || owner != other.owner)
                _invalid_parameter_noinfo();
            return node != other.node;
        }
    };
    int unk0;
    List map;
    bool empty() const
    {
        return map.count == 0;
    }
    iterator begin()
    {
        return iterator(&map, map.head->next);
    }
    iterator end()
    {
        return iterator(&map, map.head);
    }
};
} // namespace ECBase
class CAmbientDialogManager
{
  public:
    void ResetEntryTimers();
    int unk0;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry *> entries;
};
// FUNCTION: 0x006FE8A0
void CAmbientDialogManager::ResetEntryTimers()
{
    if (!entries.empty())
    {
        ECBase::ECHashMap<unsigned int, AmbientDialogEntry *>::iterator it = entries.begin();
        do
        {
            AmbientDialogEntry *entry = it->second;
            if (entry)
                entry->timer = 0.0;
            ++it;
        } while (it != entries.end());
    }
}

// From src/Conversation/0x007D2170_Stage_GetBounds.cpp
#include <xmmintrin.h>
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#include "Quaternion.h"        // verified class header (tools/adopt.py)

namespace Gff4
{
}

__declspec(align(16)) struct BoundsVec4
{
    float x, y, z, w;
};

struct BoundsVec4u
{
    float x, y, z, w;
    __forceinline BoundsVec4u()
    {
    }
    __forceinline BoundsVec4u(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
};

class Stage
{
  public:
    void *data;
    unsigned size;

    unsigned GetPlaceCount();
    void *GetPlaceAt(void *out, unsigned int index);
    unsigned GetCameraCount();
    void *GetCameraAt(void *out, unsigned int index);
    char GetBounds(float *stagePosition, const Quaternion *stageOrientation, float *outMin, float *outMax);
};

// FUNCTION: 0x007D2170
char Stage::GetBounds(float *stagePosition, const Quaternion *stageOrientation, float *outMin, float *outMax)
{
    unsigned placeCount = GetPlaceCount();
    unsigned cameraCount = GetCameraCount();
    if (placeCount + cameraCount < 1)
        return 0;

    outMin[0] = 65505.0f;
    outMin[1] = 65505.0f;
    outMin[2] = 65505.0f;
    outMax[0] = -65505.0f;
    outMax[1] = -65505.0f;
    outMax[2] = -65505.0f;

    unsigned i = 0;
    if (placeCount > 0)
    {
        do
        {
            BoundsVec4u def(0.0f, 0.0f, 0.0f);
            BoundsVec4u vec;
            Gff4::StructReader local40;
            Gff4::StructReader *sr = (Gff4::StructReader *)GetPlaceAt(&local40, i);
            int tv[4];
            BoundsVec4 rot;
            sr->ReadFloatVector3(&vec, sr->GetTemplateView(tv)->FindFieldById(4), &def.x);
            BoundsVec4 *r =
                (BoundsVec4 *)Quaternion::RotateVector((Vector3 *)&rot, stageOrientation, (const Vector3 *)&vec);
            __m128 v = _mm_add_ps(*(__m128 *)r, *(__m128 *)stagePosition);
            *(__m128 *)outMin = _mm_min_ps(*(__m128 *)outMin, v);
            *(__m128 *)outMax = _mm_max_ps(*(__m128 *)outMax, v);
            ++i;
        } while (i < placeCount);
    }

    i = 0;
    if (cameraCount > 0)
    {
        do
        {
            BoundsVec4u def(0.0f, 0.0f, 0.0f);
            BoundsVec4u vec;
            Gff4::StructReader local20;
            Gff4::StructReader *sr = (Gff4::StructReader *)GetCameraAt(&local20, i);
            int tv[4];
            BoundsVec4 rot;
            sr->ReadFloatVector3(&vec, sr->GetTemplateView(tv)->FindFieldById(4), &def.x);
            BoundsVec4 *r =
                (BoundsVec4 *)Quaternion::RotateVector((Vector3 *)&rot, stageOrientation, (const Vector3 *)&vec);
            __m128 v = _mm_add_ps(*(__m128 *)stagePosition, *(__m128 *)r);
            *(__m128 *)outMin = _mm_min_ps(*(__m128 *)outMin, v);
            *(__m128 *)outMax = _mm_max_ps(*(__m128 *)outMax, v);
            ++i;
        } while (i < cameraCount);
    }

    outMin[0] = outMin[0] - 1.0f;
    outMin[1] = outMin[1] - 1.0f;
    outMin[2] = outMin[2] - 1.0f;
    outMax[0] = outMax[0] + 1.0f;
    outMax[1] = outMax[1] + 1.0f;
    outMax[2] = outMax[2] + 1.0f;
    return 1;
}

// From src/Conversation/0x007E26E0_CutscenePlayer_CutscenePlayer.cpp
#include "Resources.h"
#include "EclipseGame.h"
#include "Gff4/ImageView.h"
#include "ResourceHandle.h"
#include "Quaternion.h" // verified class header (tools/adopt.py)

extern float g_shadowRangeOverrideSq;
extern unsigned int DAT_00AF046C;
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
#include "ECBase/ECDynArray.h"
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
class CutscenePlayer
{
  public:
    struct BindRecord
    {
        char pad[0x3C];
        ECBase::ECDynArray<ECBase::ECString> animationTreeNames;
    };
    CutscenePlayer(const ECBase::ECString &resourceName);
    void Load(Gff4::StructReader *, bool);
    CCArea *area;
    float fps, runTime, clock, accumulator;
    int lastFrame;
    bool ended;
    Graphics::ISceneInstance *scene, *savedScene;
    float savedShadowRangeSq;
    bool lightOcclusion;
    ECBase::ECString unk2C, stageResRef;
    __declspec(align(16)) Math::Vector4f viewPosition;
    Quaternion viewOrientation;
    float viewFov;
    int state;
    unsigned char ownsScene, flags;
    __declspec(align(16)) Math::Vector4f stagePosition;
    Quaternion stageOrientation;
    Resources field0xC0;
    void *stageData;
    unsigned int stageSize;
    ECBase::ECString endScript;
    int speakingLines;
    ECBase::ECDynArray<BindRecord> bindRecords;
    ECBase::ECDynArray<unsigned int> usedObjectIds;
    Resources cutsceneResource;
    bool holdAtEnd, yieldWhileBinding;
    int warmUp;
    bool seekMode, playedThrough, showLoadingScene, animSoundEvents, playUntilVoCompletes, stageAtCurrentLocation,
        periodicRealignment;
    unsigned int stageSpeakerId;
    ECBase::ECString animatic, blendtree, blendtreeName;
    int unk178, henchmanCounter;
    __declspec(align(16)) Math::Vector4f conversationTurnOffset;
    ECBase::ECDynArray<float> skipMarkers;
    ECBase::ECDynArray<ECBase::ECString> soundProjects;
    float jumpTarget;
    bool skipped;
    ECBase::ECDynArray<ResourceHandle> preloads;
    ECBase::ECDynArray<EC::Cutscene::Actor *> actors;
    EC::Cutscene::Actor *cameraActor;
    ECBase::ECDynArray<EC::Cutscene::Curve *> lodCurves;
    __declspec(align(16)) Math::Vector4f lodOriginPos;
    Quaternion lodOriginOri;
    ECBase::ECString henchmanTag;
    EC::Cutscene::Actor *henchmanActor;
    struct
    {
        unsigned int *entries;
        unsigned int data, size;
        __forceinline void Clear()
        {
            entries = 0;
            data = 0;
            size = 0;
        }
    } henchmanActions;
    Conversation *conversation;
    int lineId;
    unsigned int ownerId;
};

struct ImageData
{
    unsigned int *data;
    unsigned int size;
};
__forceinline bool ValidImage(const ImageData &image)
{
    return image.data && image.size > 0x1c && image.data[0] == 0x20464647 && image.data[1] == 0x302e3456;
}

// FUNCTION: 0x007E26E0
CutscenePlayer::CutscenePlayer(const ECBase::ECString &resourceName)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f), lastFrame(0), ended(false), scene(0),
      savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq), lightOcclusion(false), unk2C(), stageResRef(),
      viewOrientation(InitializePosition(viewPosition), 0, 0, 1), viewFov(45.0f), state(2), ownsScene(0), flags(0),
      stageOrientation(InitializePosition(stagePosition), 0, 0, 1), field0xC0(), stageData(0), stageSize(0),
      endScript(), speakingLines(0), bindRecords(), usedObjectIds(), cutsceneResource(), holdAtEnd(false),
      yieldWhileBinding(true), seekMode(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true),
      periodicRealignment(false), animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((unsigned int)InitializePosition(conversationTurnOffset)), soundProjects(), jumpTarget(0.0f),
      skipped(false), preloads(), actors(), cameraActor(0), lodCurves(),
      lodOriginOri(InitializePosition(lodOriginPos), 0, 0, 1), henchmanTag(), henchmanActor(0)
{
    henchmanActions.Clear();
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->captureFrameRate != 0.0f)
        {
            fps = EclipseGame::Get()->captureFrameRate;
        }
    }
    unk2C = resourceName;
    cutsceneResource = Resources::Find((void *)&resourceName, DAT_00AF046C);
    if (!cutsceneResource.resource)
    {
        *(volatile int *)&state = 6;
        return;
    }
    unsigned int size = cutsceneResource.Size();
    unsigned int *data = (unsigned int *)cutsceneResource.Data();
    ImageData image;
    image.data = data;
    image.size = size;
    if (!ValidImage(image))
    {
        state = 6;
        return;
    }
    int reader[4];
    ((Gff4::ImageView *)&image)->GetRootStructReader(reader);
    Load((Gff4::StructReader *)reader, true);
}

// From src/unknown/0x005D0AB0_Map_FindValue.cpp
#include "Map.h"
#include "ECBase/ECDynArray.h"

typedef Map<int, ECBase::ECDynArray<void *> *> TeamMap;

// FUNCTION: 0x005D0AB0
template <> TeamMap *&Map<int, TeamMap *>::FindValue(const int &key)
{
    Tree::iterator f;
    f = entries.find(key);
    return f != entries.end() ? f->second : defaultValue;
}
