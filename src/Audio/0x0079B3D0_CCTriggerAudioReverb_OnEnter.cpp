#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include <list>
#include "CCTriggerAudioReverb.h"

// the exe calls this out of line
namespace std {
template<> void list<unsigned int>::push_back(const unsigned int& value);
}
// Candidate for 0x0079B3D0 CCTriggerAudioReverb::OnEnter.
class SoundManager {
public:
    static void* Get();
    void SetReverbPreset(void* nameWString, float unused, float time);
};



// FUNCTION: 0x0079B3D0
void CCTriggerAudioReverb::OnEnter(bool controlled)
{
    if (controlled) {
        float time = -1.0f;
        float unused = 0.0f;
        ((SoundManager*)SoundManager::Get())->SetReverbPreset(&this->reverbString, unused, time);
        CCArea* area = this->GetArea();
        if (area != 0) {
            unsigned int v = this->CGameObject_data.Get();
            ((std::list<unsigned int>*)((char*)area + 0x12c))->push_back(v);
        }
    }
}
