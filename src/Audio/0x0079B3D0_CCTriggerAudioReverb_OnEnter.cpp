// Candidate for 0x0079B3D0 CCTriggerAudioReverb::OnEnter.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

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

class CGameObject {
public:
    virtual ~CGameObject();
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
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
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

class CCTrigger : public CGameObject {
public:
    int pad0[(0x510 - 4) / 4];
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
            unsigned int v = ((SmartData::Attribute*)((char*)this + 4))->Get();
            ((std::list<unsigned int>*)((char*)area + 0x12c))->push_back(v);
        }
    }
}
