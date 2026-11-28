#include "ECBase/ECString.h"
#include <xmmintrin.h>

struct __declspec(align(16)) V4
{
    float x, y, z, w;
};

class SoundEventInstance
{
  public:
    char pad[0xc8];
    SoundEventInstance();
    ~SoundEventInstance();
    bool IsPlaying(int arg);
    void SetReverbPresetName(const ECBase::ECString &name);
    bool Resolve(const ECBase::ECString &name, bool loadProject, bool precache, bool mode);
    bool Start(int startArg, bool cutsceneScale);
    static void *operator new(unsigned size)
    {
        return ::operator new(size);
    }
    static void operator delete(void *p)
    {
        ::operator delete(p);
    }
};

class SoundEmitter
{
  public:
    char pad[0x60];
    SoundEmitter();
    void SetPosition(const V4 *position);
    void SetFromRotation(void *quat);
    void AttachInstance(void *instance);
    static void *operator new(unsigned size)
    {
        return ::operator new(size);
    }
    static void operator delete(void *p)
    {
        ::operator delete(p);
    }
};

class SoundManager
{
  public:
    static SoundManager *Get();
    V4 *GetListenerPosition(V4 *out);
    void StopByPath(const ECBase::ECString &path);
};

class FaceAnimObj
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool Play(const ECBase::ECString &anim, const ECBase::ECString &group, SoundEventInstance *ev, int a,
                      int b);
};

class FaceHolder
{
  public:
    virtual void v0();
    virtual void v1();
    virtual FaceAnimObj *GetFace();
};

namespace FacialAnimation
{
class FacialAnimationManager
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool LoadAnimSet(const ECBase::ECString &name);
    static FacialAnimationManager *Get();
};
} // namespace FacialAnimation

class ModelBase
{
  public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual FaceHolder *GetHolder();
};

class AnimModelLods
{
  public:
    int pad;
    ModelBase *currentModel;
};

class AnimBase
{
  public:
    virtual ~AnimBase();
    bool StopVoice(bool deleteEmitter, bool cancelFade);
    void *GetOrientation(void *outQuat);
    V4 *GetPosition(void *outPosition);
    bool PlayVoice(const ECBase::ECString &faceAnim, const ECBase::ECString &faceGroup,
                   const ECBase::ECString &eventName, bool faceSync, bool keepPrevious, ECBase::ECString *reverbPreset);

    int pad0[(0x18 - 4) / 4];
    AnimModelLods *modelLods;
    int pad1[(0x1A8 - 0x1C) / 4];
    bool voiceAtListener;
    SoundEventInstance *voiceEvent;
    SoundEmitter *voiceEmitter;
    ECBase::ECString faceAnimName;
};

// FUNCTION: 0x00A5DA60
bool AnimBase::PlayVoice(const ECBase::ECString &faceAnim, const ECBase::ECString &faceGroup,
                         const ECBase::ECString &eventName, bool faceSync, bool keepPrevious,
                         ECBase::ECString *reverbPreset)
{
    SoundEventInstance *inst = 0;
    if (eventName.empty())
    {
    A:
        if (!keepPrevious)
            goto stop;
    }
    else
    {
        if (keepPrevious)
        {
            if (voiceEvent != 0 && voiceEvent->IsPlaying(1))
                return false;
            goto A;
        }
    stop:
        StopVoice(false, false);
        SoundManager::Get()->StopByPath(eventName);
    }
    inst = new SoundEventInstance;
    if (!inst->Resolve(eventName, false, false, keepPrevious))
    {
        if (inst)
        {
            inst->~SoundEventInstance();
            operator delete(inst);
        }
        return false;
    }
    if (keepPrevious)
    {
        StopVoice(false, false);
        SoundManager::Get()->StopByPath(eventName);
    }
    voiceEvent = inst;
    if (reverbPreset)
        inst->SetReverbPresetName(*reverbPreset);
    if (voiceEmitter == 0)
    {
        V4 tmp;
        SoundEmitter *em = new SoundEmitter;
        voiceEmitter = em;
        voiceEmitter->SetFromRotation(GetOrientation(&tmp));
        V4 *p;
        V4 pos;
        if (voiceAtListener)
        {
            p = SoundManager::Get()->GetListenerPosition(&tmp);
            ((SoundEmitter *)voiceEmitter)->SetPosition(p);
        }
        else
        {
            tmp.x = 0.0f;
            tmp.y = 0.0f;
            tmp.z = 1.8f;
            V4 out;
            V4 *q = GetPosition(&out);
            _mm_store_ps(&pos.x, _mm_add_ps(_mm_load_ps(&q->x), _mm_load_ps(&tmp.x)));
            ((SoundEmitter *)voiceEmitter)->SetPosition(&pos);
        }
    }
    ((SoundEmitter *)voiceEmitter)->AttachInstance(voiceEvent);
    if (voiceEvent != 0 && !faceAnim.empty() && !faceGroup.empty())
    {
        ModelBase *m = modelLods->currentModel;
        if (m)
        {
            FaceHolder *h = m->GetHolder();
            if (h)
            {
                FaceAnimObj *f = h->GetFace();
                if (f)
                {
                    if (FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(faceAnim))
                    {
                        faceAnimName = faceAnim;
                        if (f->Play(faceAnim, faceGroup, faceSync ? voiceEvent : 0, 0, 0))
                            return true;
                    }
                }
            }
        }
        return voiceEvent->Start(0, false);
    }
    return false;
}
