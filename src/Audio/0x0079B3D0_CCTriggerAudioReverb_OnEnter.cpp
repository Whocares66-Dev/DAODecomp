// Candidate for 0x0079B3D0 CCTriggerAudioReverb::OnEnter.

#include "CGameObject.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T>
struct list {
    void push_back(const T& v);
};
}

class SoundManager {
public:
    static void* Get();
    void SetReverbPreset(void* nameWString, float unused, float time);
};

class CCObject : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual int GetArea();
};

class CCTrigger : public CCObject {
public:
    int pad0[(0x510 - sizeof(CCObject)) / 4];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    void* reverbString;
    void OnEnter(bool controlled);
};

// FUNCTION: 0x0079B3D0
void CCTriggerAudioReverb::OnEnter(bool controlled)
{
    if (controlled) {
        float time = -1.0f;
        float unused = 0.0f;
        ((SoundManager*)SoundManager::Get())->SetReverbPreset(&this->reverbString, unused, time);
        int area = this->GetArea();
        if (area != 0) {
            unsigned int v = this->CGameObject_data.Get();
            ((std::list<unsigned int>*)((char*)area + 0x12c))->push_back(v);
        }
    }
}
