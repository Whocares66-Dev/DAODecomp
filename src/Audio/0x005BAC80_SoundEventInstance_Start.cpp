// Candidate for 0x005BAC80 SoundEventInstance::Start.

#include <string.h>
#include "EclipsePrivate/CContent.h"

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    void FindOrAppend(T *item);
};
} // namespace ECBase

class MusicController
{
  public:
    bool PlayTrack(void *trackInfo);
};

template <class T> class WStringMap
{
  public:
    T *GetFoundValue(void *found);
    T *Find(void *outResult, void *key); // 0x00A5E9F0
};

#pragma pack(push, 1)
struct SoundMapValue
{
    int a;
    int b;
    unsigned char c;
};

struct Blob
{
    int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10;
};

class SoundManager
{
  public:
    static SoundManager *Get();
    char pad0[0x28];
    Blob settings;
    char padsettings[8];
    int field5c;
    char pad1[0x120 - 0x60];
    MusicController *musicController;
    void TestOcclusion(void *instance, bool atStart);
};

class SoundEventInstance
{
  public:
    int unk0;
    int unk4;
    float timeSinceStart;
    float timeAudible;
    char pad0[0x34 - 0x10];
    float distanceScale;
    char pad1[0x70 - 0x38];
    EclipsePrivate::CContent *content;
    char pad2[0x98 - 0x74];
    ECBase::ECString musicTrack;
    char pad3[0xc0 - 0xb4];
    unsigned char notWanted;

    bool Start(int startArg, bool cutsceneScale);
    void OnStart();
    bool ApplyEventProperties();
    bool ApplyMaxDistanceScale();
    bool GetCategoryName(void *outWstring);
    bool SetParameter(void *name, float value, int arg);
    bool GetLengthMs(void *a, void *b);
};

__forceinline Blob &Settings(SoundManager *mgr)
{
    return mgr->settings;
}

// Preserve the volatile virtual-slot load used by this caller.
__forceinline bool PlayContent(EclipsePrivate::CContent *c, volatile int &flag)
{
    typedef bool(__thiscall * PlayFunction)(EclipsePrivate::CContent *, int);
    void **methods = *(void **volatile *)c;
    return ((PlayFunction)methods[3])(c, flag);
}

#pragma strict_gs_check(on)
// FUNCTION: 0x005BAC80
bool SoundEventInstance::Start(volatile int startArg, bool cutsceneScale)
{
    Blob snap;
    if (content != 0)
    {
        snap = Settings(SoundManager::Get());
        OnStart();
        if (musicTrack.size() != 0)
        {
            if (SoundManager::Get()->musicController != 0)
            {
                MusicController *mc = SoundManager::Get()->musicController;
                mc->PlayTrack(&musicTrack);
            }
        }
        struct
        {
            char outbuf[12];
            ECBase::ECString name;
        } category;
        if (content->EnsureEventLoaded())
        {
            ApplyEventProperties();
            GetCategoryName(&category.name);
            if (cutsceneScale)
            {
                int m = SoundManager::Get()->field5c;
                if (m == 4 || m == 5)
                {
                    int idx = ((ECBase::ECString *)&category.name)->Find(L"VO", 0);
                    if (idx < 0 && distanceScale == 1.0f)
                    {
                        if (category.name != L"CRambient_ss")
                        {
                            if (category.name != L"dog_main")
                            {
                                if (category.name != L"dog_ambient")
                                {
                                    distanceScale = *(float *)&snap.v1;
                                    ApplyMaxDistanceScale();
                                }
                            }
                        }
                        {
                            ECBase::ECString p(L"cutscene");
                            SetParameter(&p, 1.0f, 0);
                        }
                    }
                }
            }
            SoundManager::Get()->TestOcclusion(this, true);
            EclipsePrivate::CContent *c = content;
            if (PlayContent(c, startArg))
            {
                notWanted = 0;
                SoundEventInstance *self = this;
                ((ECBase::ECDynArray<SoundEventInstance *> *)((char *)SoundManager::Get() + 0xa8))->FindOrAppend(&self);
                timeSinceStart = 0.0f;
                if (category.name.size() != 0)
                {
                    SoundMapValue *__restrict node =
                        (SoundMapValue *)((WStringMap<int> *)((char *)SoundManager::Get() + 0xf4))
                            ->Find(category.outbuf, &category.name);
                    SoundMapValue copy = *node;
                    if (copy.c != 0)
                    {
                        int *pv = ((WStringMap<int> *)((char *)SoundManager::Get() + 0xf4))->GetFoundValue(&copy);
                        int *P = (int *)*pv;
                        P[1] += 1;
                    }
                }
                if (content->IsPlaying(true))
                {
                    timeAudible = 0.0f;
                    GetLengthMs(this, 0);
                }
            }
        }
        else
        {
            return false;
        }
    }
    if (timeSinceStart >= 0.0f)
        return true;
    return false;
}
