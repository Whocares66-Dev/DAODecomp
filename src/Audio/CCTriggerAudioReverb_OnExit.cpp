// The original translation unit of the object 0x0079AB70..0x0079ACF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CCTriggerAudioReverb.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "SoundManager.h"
#include "ECStack.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include <list>

// The executable calls these out of line.
template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();

template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value);

static __forceinline void ReverbFromTrigger(CCTriggerAudioReverb *t)
{
    ECBase::ECString s;
    s = t->reverbString;
    SoundManager::Get()->SetReverbPreset(s, 0.0f, -1.0f);
}

// FUNCTION: 0x0079AB70
void CCTriggerAudioReverb::OnExit(bool controlled)
{
    if (controlled)
    {
        CCArea *area = GetArea();
        if (area != 0)
        {
            unsigned int v = CGameObject_data.Get();
            area->reverbStack.ListRemoveValue(&v);
            ECBase::ECList<unsigned int>::Cursor it;
            static_cast<ECStack<unsigned int> *>(static_cast<ECBase::ECList<unsigned int> *>(&area->reverbStack))
                ->Top(&it);
            if (it.second)
            {
                unsigned int *p = area->reverbStack.DerefValidListIterator(&it);
                unsigned int id = *p;
                CCTriggerAudioReverb *t = static_cast<CCTriggerAudioReverb *>(g_clientExoApp->GetTriggerById(id));
                if (t != 0)
                {
                    ReverbFromTrigger(t);
                }
            }
            else
            {
                area->ApplyReverbPreset(-1.0f);
            }
        }
        else
        {
            SoundManager::Get()->SetReverbPreset(L"", 0.0f, -1.0f);
        }
    }
}
