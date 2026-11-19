#include <xmmintrin.h>

namespace std {
struct wstring {
    int pad[5];
    unsigned size;
    unsigned cap;
    wstring& operator=(const wstring& o);
};
}

struct __declspec(align(16)) V4 {
    float x, y, z, w;
};

void* operator_new(unsigned int size);
void operator_delete(void* p);

class SoundEventInstance {
public:
    char pad[0xc8];
    SoundEventInstance();
    ~SoundEventInstance();
    bool IsPlaying(int arg);
    void SetReverbPresetName(const std::wstring& name);
    bool Resolve(const std::wstring& name, bool loadProject, bool precache, bool mode);
    bool Start(int startArg, bool cutsceneScale);
    static void* operator new(unsigned size) { return operator_new(size); }
    static void operator delete(void* p) { operator_delete(p); }
};

class SoundEmitter {
public:
    char pad[0x60];
    SoundEmitter();
    void SetPosition(const V4* position);
    void AttachInstance(void* instance);
    static void* operator new(unsigned size) { return operator_new(size); }
    static void operator delete(void* p) { operator_delete(p); }
};

class FacingDirection {
public:
    void SetFromRotation(void* quat);
};

class SoundManager {
public:
    static SoundManager* Get();
    V4* GetListenerPosition(V4* out);
    void StopByPath(const std::wstring& path);
};

class FaceAnimObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool Play(const std::wstring& anim, const std::wstring& group, SoundEventInstance* ev, int a, int b);
};

class FaceHolder {
public:
    virtual void v0();
    virtual void v1();
    virtual FaceAnimObj* GetFace();
};



namespace FacialAnimation {
class FacialAnimationManager {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool LoadAnimSet(const std::wstring& name);
    static FacialAnimationManager* Get();
};
}

class ModelBase {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual FaceHolder* GetHolder();
};

class AnimModelLods {
public:
    int pad;
    ModelBase* currentModel;
};

class AnimBase {
public:
    virtual ~AnimBase();
    bool StopVoice(bool deleteEmitter, bool cancelFade);
    void* GetOrientation(void* outQuat);
    V4* GetPosition(void* outPosition);
    bool PlayVoice(const std::wstring& faceAnim, const std::wstring& faceGroup, const std::wstring& eventName, bool faceSync, bool keepPrevious, std::wstring* reverbPreset);

    int pad0[(0x18 - 4) / 4];
    AnimModelLods* modelLods;
    int pad1[(0x1A8 - 0x1C) / 4];
    bool voiceAtListener;
    SoundEventInstance* voiceEvent;
    FacingDirection* voiceEmitter;
    std::wstring faceAnimName;
};

// FUNCTION: 0x00A5DA60
bool AnimBase::PlayVoice(const std::wstring& faceAnim, const std::wstring& faceGroup, const std::wstring& eventName, bool faceSync, bool keepPrevious, std::wstring* reverbPreset)
{
    SoundEventInstance* inst = 0;
    if (eventName.size == 0) {
    A:
        if (!keepPrevious)
            goto stop;
    } else {
        if (keepPrevious) {
            if (voiceEvent != 0 && voiceEvent->IsPlaying(1))
                return false;
            goto A;
        }
    stop:
        StopVoice(false, false);
        SoundManager::Get()->StopByPath(eventName);
    }
    inst = new SoundEventInstance;
    if (!inst->Resolve(eventName, false, false, keepPrevious)) {
        if (inst) {
            inst->~SoundEventInstance();
            operator delete(inst);
        }
        return false;
    }
    if (keepPrevious) {
        StopVoice(false, false);
        SoundManager::Get()->StopByPath(eventName);
    }
    voiceEvent = inst;
    if (reverbPreset)
        inst->SetReverbPresetName(*reverbPreset);
    if (voiceEmitter == 0) {
        V4 tmp;
        SoundEmitter* em = new SoundEmitter;
        voiceEmitter = (FacingDirection*)em;
        voiceEmitter->SetFromRotation(GetOrientation(&tmp));
        V4* p;
        V4 pos;
        if (voiceAtListener) {
            p = SoundManager::Get()->GetListenerPosition(&tmp);
            ((SoundEmitter*)voiceEmitter)->SetPosition(p);
        } else {
            tmp.x = 0.0f;
            tmp.y = 0.0f;
            tmp.z = 1.8f;
            V4 out;
            V4* q = GetPosition(&out);
            _mm_store_ps(&pos.x, _mm_add_ps(_mm_load_ps(&q->x), _mm_load_ps(&tmp.x)));
            ((SoundEmitter*)voiceEmitter)->SetPosition(&pos);
        }
    }
    ((SoundEmitter*)voiceEmitter)->AttachInstance(voiceEvent);
    if (voiceEvent != 0 && faceAnim.size != 0 && faceGroup.size != 0) {
        ModelBase* m = modelLods->currentModel;
        if (m) {
            FaceHolder* h = m->GetHolder();
            if (h) {
                FaceAnimObj* f = h->GetFace();
                if (f) {
                    if (FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(faceAnim)) {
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
