#include "CCTriggerAudioReverb.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "SoundManager.h"
#include "ECStack.h"

template<> std::pair<std::list<unsigned int>::iterator, bool>::pair();

static __forceinline void ReverbFromTrigger(CCTriggerAudioReverb* t)
{
    ECBase::ECString s;
    s = t->reverbString;
    SoundManager::Get()->SetReverbPreset(s, 0.0f, -1.0f);
}

// FUNCTION: 0x0079AB70
void CCTriggerAudioReverb::OnExit(bool controlled)
{
    if (controlled) {
        CCArea* area = GetArea();
        if (area != 0) {
            unsigned int v = CGameObject_data.Get();
            area->reverbStack.ListRemoveValue(&v);
            ECBase::ECList<unsigned int>::Cursor it;
            reinterpret_cast<ECStack<unsigned int>*>(&area->reverbStack)->Top(&it);
            if (it.second) {
                unsigned int* p = area->reverbStack.DerefValidListIterator(&it);
                unsigned int id = *p;
                CCTriggerAudioReverb* t = static_cast<CCTriggerAudioReverb*>(g_clientExoApp->GetTriggerById(id));
                if (t != 0) {
                    ReverbFromTrigger(t);
                }
            } else {
                area->ApplyReverbPreset(-1.0f);
            }
        } else {
            SoundManager::Get()->SetReverbPreset(L"", 0.0f, -1.0f);
        }
    }
}
