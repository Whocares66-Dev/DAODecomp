#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const wchar_t*);


extern wchar_t g_emptyString[];
void __cdecl operator_delete(void* p);

class SoundEventInstance {
public:
    ~SoundEventInstance();
};

class SoundEmitter {
public:
    ~SoundEmitter();
};

class FaceAnimPlayer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual bool StopFace(bool a, bool b);
    virtual void vf20();
};

class FaceChannel {
public:
    virtual void vf00();
    virtual void vf04();
    virtual FaceAnimPlayer* GetPlayer();
};

class ModelInstance {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual FaceChannel* GetChannel();
};

class AnimModelLods {
public:
    char pad0[4];
    ModelInstance* currentModel;
};

namespace FacialAnimation {
    class FacialAnimationManager {
    public:
        static FacialAnimationManager* Get();
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void vf0C();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void UnloadAnimSet(void* name);
    };
}

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x1A8 - 0x1C];
    bool voiceAtListener;
    char pad2[3];
    SoundEventInstance* voiceEvent;
    SoundEmitter* voiceEmitter;
    std::wstring faceAnimName;

    bool StopVoice(bool deleteEmitter, bool cancelFade);
};

// FUNCTION: 0x00A5D360
bool AnimBase::StopVoice(bool deleteEmitter, bool cancelFade)
{
    bool result = true;
    ModelInstance* m = modelLods->currentModel;
    if (m != 0) {
        FaceChannel* c = m->GetChannel();
        if (c != 0) {
            FaceAnimPlayer* p = c->GetPlayer();
            if (p != 0) {
                unsigned char r = (unsigned char)p->StopFace(false, true);
                result = (r & 1) != 0;
                if (cancelFade) {
                    p->vf20();
                }
            }
        }
    }
    SoundEventInstance* ev = voiceEvent;
    if (ev != 0) {
        ev->~SoundEventInstance();
        operator_delete(ev);
        voiceEvent = 0;
    }
    if (deleteEmitter) {
        SoundEmitter* em = voiceEmitter;
        if (em != 0) {
            em->~SoundEmitter();
            operator_delete(em);
            voiceEmitter = 0;
        }
    }
    if (faceAnimName.size() != 0) {
        FacialAnimation::FacialAnimationManager* mgr = FacialAnimation::FacialAnimationManager::Get();
        mgr->UnloadAnimSet(&faceAnimName);
    }
    faceAnimName = g_emptyString;
    return result;
}
